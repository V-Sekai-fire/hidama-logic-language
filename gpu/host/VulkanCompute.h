// VulkanCompute.h - the smallest Vulkan compute host for the relation kernels: one device, host-visible
// storage buffers, one pipeline per SPIR-V module, one submit and fence per dispatch. Vulkan only (no
// vendor API), so the same SPIR-V runs on RADV, Turnip/Adreno, NVIDIA, Dozen and lavapipe.
#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace relation_gpu {

inline void check(VkResult result, char const* what) {
	if (result != VK_SUCCESS) {
		std::fprintf(stderr, "vulkan: %s failed (%d)\n", what, (int)result);
		std::exit(2);
	}
}

struct Buffer {
	VkBuffer buffer = VK_NULL_HANDLE;
	VkDeviceMemory memory = VK_NULL_HANDLE;
	void* mapped = nullptr;
	VkDeviceSize size = 0;
};

struct Device {
	VkInstance instance = VK_NULL_HANDLE;
	VkPhysicalDevice physical = VK_NULL_HANDLE;
	VkDevice device = VK_NULL_HANDLE;
	VkQueue queue = VK_NULL_HANDLE;
	uint32_t queueFamily = 0;
	VkCommandPool commandPool = VK_NULL_HANDLE;
	std::string name;

	// `wanted`: a substring of the device name (RELATION_GPU), else the first device with a compute queue.
	void open(char const* wanted) {
		VkApplicationInfo application{ VK_STRUCTURE_TYPE_APPLICATION_INFO };
		application.apiVersion = VK_API_VERSION_1_1;
		VkInstanceCreateInfo instanceInfo{ VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
		instanceInfo.pApplicationInfo = &application;
		check(vkCreateInstance(&instanceInfo, nullptr, &instance), "vkCreateInstance");
		uint32_t count = 0;
		vkEnumeratePhysicalDevices(instance, &count, nullptr);
		std::vector<VkPhysicalDevice> devices(count);
		vkEnumeratePhysicalDevices(instance, &count, devices.data());
		for (VkPhysicalDevice candidate : devices) {
			VkPhysicalDeviceProperties properties;
			vkGetPhysicalDeviceProperties(candidate, &properties);
			if (wanted && *wanted && !std::strstr(properties.deviceName, wanted))
				continue;
			uint32_t familyCount = 0;
			vkGetPhysicalDeviceQueueFamilyProperties(candidate, &familyCount, nullptr);
			std::vector<VkQueueFamilyProperties> families(familyCount);
			vkGetPhysicalDeviceQueueFamilyProperties(candidate, &familyCount, families.data());
			for (uint32_t family = 0; family < familyCount; family++) {
				if (families[family].queueFlags & VK_QUEUE_COMPUTE_BIT) {
					physical = candidate;
					queueFamily = family;
					name = properties.deviceName;
					break;
				}
			}
			if (physical)
				break;
		}
		if (!physical) {
			std::fprintf(stderr, "vulkan: no compute device%s%s\n", wanted ? " matching " : "", wanted ? wanted : "");
			std::exit(2);
		}
		float priority = 1.0f;
		VkDeviceQueueCreateInfo queueInfo{ VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
		queueInfo.queueFamilyIndex = queueFamily;
		queueInfo.queueCount = 1;
		queueInfo.pQueuePriorities = &priority;
		VkDeviceCreateInfo deviceInfo{ VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
		deviceInfo.queueCreateInfoCount = 1;
		deviceInfo.pQueueCreateInfos = &queueInfo;
		check(vkCreateDevice(physical, &deviceInfo, nullptr, &device), "vkCreateDevice");
		vkGetDeviceQueue(device, queueFamily, 0, &queue);
		VkCommandPoolCreateInfo poolInfo{ VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
		poolInfo.queueFamilyIndex = queueFamily;
		poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
		check(vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool), "vkCreateCommandPool");
	}

	Buffer makeBuffer(VkDeviceSize bytes) {
		Buffer made;
		made.size = bytes < 4 ? 4 : bytes; // a zero-length relation still binds a valid buffer
		VkBufferCreateInfo bufferInfo{ VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
		bufferInfo.size = made.size;
		bufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
		check(vkCreateBuffer(device, &bufferInfo, nullptr, &made.buffer), "vkCreateBuffer");
		VkMemoryRequirements requirements;
		vkGetBufferMemoryRequirements(device, made.buffer, &requirements);
		VkPhysicalDeviceMemoryProperties memory;
		vkGetPhysicalDeviceMemoryProperties(physical, &memory);
		VkMemoryPropertyFlags wantedFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
		uint32_t type = UINT32_MAX;
		for (uint32_t i = 0; i < memory.memoryTypeCount; i++)
			if ((requirements.memoryTypeBits & (1u << i)) && (memory.memoryTypes[i].propertyFlags & wantedFlags) == wantedFlags) {
				type = i;
				break;
			}
		if (type == UINT32_MAX) {
			std::fprintf(stderr, "vulkan: no host-visible coherent memory\n");
			std::exit(2);
		}
		VkMemoryAllocateInfo allocateInfo{ VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
		allocateInfo.allocationSize = requirements.size;
		allocateInfo.memoryTypeIndex = type;
		check(vkAllocateMemory(device, &allocateInfo, nullptr, &made.memory), "vkAllocateMemory");
		check(vkBindBufferMemory(device, made.buffer, made.memory, 0), "vkBindBufferMemory");
		check(vkMapMemory(device, made.memory, 0, VK_WHOLE_SIZE, 0, &made.mapped), "vkMapMemory");
		return made;
	}

	void freeBuffer(Buffer& buffer) {
		vkUnmapMemory(device, buffer.memory);
		vkDestroyBuffer(device, buffer.buffer, nullptr);
		vkFreeMemory(device, buffer.memory, nullptr);
		buffer = {};
	}
};

// One compute pipeline whose bindings 0..count-1 are storage buffers in set 0.
struct Kernel {
	Device* device = nullptr;
	uint32_t bindingCount = 0;
	VkShaderModule module = VK_NULL_HANDLE;
	VkDescriptorSetLayout setLayout = VK_NULL_HANDLE;
	VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
	VkPipeline pipeline = VK_NULL_HANDLE;
	VkDescriptorPool pool = VK_NULL_HANDLE;

	void load(Device& p_device, std::string const& spirvPath, uint32_t p_bindingCount) {
		device = &p_device;
		bindingCount = p_bindingCount;
		std::ifstream file(spirvPath, std::ios::binary);
		std::vector<char> code((std::istreambuf_iterator<char>(file)), {});
		if (code.empty() || code.size() % 4 != 0) {
			std::fprintf(stderr, "vulkan: bad SPIR-V %s\n", spirvPath.c_str());
			std::exit(2);
		}
		VkShaderModuleCreateInfo moduleInfo{ VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
		moduleInfo.codeSize = code.size();
		moduleInfo.pCode = (uint32_t const*)code.data();
		check(vkCreateShaderModule(device->device, &moduleInfo, nullptr, &module), "vkCreateShaderModule");
		std::vector<VkDescriptorSetLayoutBinding> bindings(bindingCount);
		for (uint32_t i = 0; i < bindingCount; i++)
			bindings[i] = { i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr };
		VkDescriptorSetLayoutCreateInfo layoutInfo{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
		layoutInfo.bindingCount = bindingCount;
		layoutInfo.pBindings = bindings.data();
		check(vkCreateDescriptorSetLayout(device->device, &layoutInfo, nullptr, &setLayout), "vkCreateDescriptorSetLayout");
		VkPipelineLayoutCreateInfo pipelineLayoutInfo{ VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
		pipelineLayoutInfo.setLayoutCount = 1;
		pipelineLayoutInfo.pSetLayouts = &setLayout;
		check(vkCreatePipelineLayout(device->device, &pipelineLayoutInfo, nullptr, &pipelineLayout), "vkCreatePipelineLayout");
		VkComputePipelineCreateInfo pipelineInfo{ VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO };
		pipelineInfo.stage = { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO };
		pipelineInfo.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
		pipelineInfo.stage.module = module;
		pipelineInfo.stage.pName = "main";
		pipelineInfo.layout = pipelineLayout;
		check(vkCreateComputePipelines(device->device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &pipeline),
		      "vkCreateComputePipelines");
		VkDescriptorPoolSize poolSize{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, bindingCount };
		VkDescriptorPoolCreateInfo poolInfo{ VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
		poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
		poolInfo.maxSets = 1;
		poolInfo.poolSizeCount = 1;
		poolInfo.pPoolSizes = &poolSize;
		check(vkCreateDescriptorPool(device->device, &poolInfo, nullptr, &pool), "vkCreateDescriptorPool");
	}

	// Bind `buffers` in order and run ceil(threads / 64) workgroups; waits for the fence.
	void dispatch(std::vector<Buffer*> const& buffers, uint32_t threads) {
		VkDescriptorSetAllocateInfo allocateInfo{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
		allocateInfo.descriptorPool = pool;
		allocateInfo.descriptorSetCount = 1;
		allocateInfo.pSetLayouts = &setLayout;
		VkDescriptorSet set;
		check(vkAllocateDescriptorSets(device->device, &allocateInfo, &set), "vkAllocateDescriptorSets");
		std::vector<VkDescriptorBufferInfo> infos(bindingCount);
		std::vector<VkWriteDescriptorSet> writes(bindingCount);
		for (uint32_t i = 0; i < bindingCount; i++) {
			infos[i] = { buffers[i]->buffer, 0, VK_WHOLE_SIZE };
			writes[i] = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
			writes[i].dstSet = set;
			writes[i].dstBinding = i;
			writes[i].descriptorCount = 1;
			writes[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
			writes[i].pBufferInfo = &infos[i];
		}
		vkUpdateDescriptorSets(device->device, bindingCount, writes.data(), 0, nullptr);
		VkCommandBufferAllocateInfo commandInfo{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
		commandInfo.commandPool = device->commandPool;
		commandInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		commandInfo.commandBufferCount = 1;
		VkCommandBuffer command;
		check(vkAllocateCommandBuffers(device->device, &commandInfo, &command), "vkAllocateCommandBuffers");
		VkCommandBufferBeginInfo beginInfo{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
		beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
		vkBeginCommandBuffer(command, &beginInfo);
		vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
		vkCmdBindDescriptorSets(command, VK_PIPELINE_BIND_POINT_COMPUTE, pipelineLayout, 0, 1, &set, 0, nullptr);
		vkCmdDispatch(command, (threads + 63) / 64, 1, 1);
		VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER };
		barrier.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
		barrier.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
		vkCmdPipelineBarrier(command,
		                     VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		                     VK_PIPELINE_STAGE_HOST_BIT,
		                     0,
		                     1,
		                     &barrier,
		                     0,
		                     nullptr,
		                     0,
		                     nullptr);
		vkEndCommandBuffer(command);
		VkFenceCreateInfo fenceInfo{ VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
		VkFence fence;
		check(vkCreateFence(device->device, &fenceInfo, nullptr, &fence), "vkCreateFence");
		VkSubmitInfo submit{ VK_STRUCTURE_TYPE_SUBMIT_INFO };
		submit.commandBufferCount = 1;
		submit.pCommandBuffers = &command;
		check(vkQueueSubmit(device->queue, 1, &submit, fence), "vkQueueSubmit");
		check(vkWaitForFences(device->device, 1, &fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
		vkDestroyFence(device->device, fence, nullptr);
		vkFreeCommandBuffers(device->device, device->commandPool, 1, &command);
		vkFreeDescriptorSets(device->device, pool, 1, &set);
	}
};

} // namespace relation_gpu
