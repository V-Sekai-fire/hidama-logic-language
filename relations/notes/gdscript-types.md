# The gdrel surface's GDScript types, grounded in Godot 4.8

The GDScript-shaped surface annotates relation parameters, query variables and vars with GDScript types. Those
map onto KHR_interactivity's types, and the mapping is validated against Godot's authoritative dump,
`extension_api.json` from Godot 4.8-stable (`tools/fetch_extension_api.sh`, the godot-sandbox way --
`godot --headless --dump-extension-api`). One dump covers both precisions: `builtin_class_sizes` lists four
build configurations.

| KHR type | GDScript type | lanes | size single / double (bytes, from 4.8) |
| --- | --- | --- | --- |
| `bool` | `bool` | - | 1 / 1 |
| `int` | `int` | - | the Variant int is always 8 |
| `float` | `float` | 1 | the Variant float is always 8 |
| `float2` | `Vector2` | 2 | 8 / 16 |
| `float3` | `Vector3` | 3 | 12 / 24 |
| `float4` | `Vector4` | 4 | 16 / 32 |
| `float3x3` | `Basis` | 9 | 36 / 72 |
| `float4x4` | `Projection` | 16 | 64 / 128 |
| `float2x2` | (none) | 4 | Godot has no 2x2 type; stays untyped (Variant) |
| `ref` | `RefCounted` | - | a reference |
| `term` | (none) | - | the dynamic default (Variant) |

`float4x4` is `Projection`, **not** `Transform3D`: Transform3D is a 3x4 affine (48 / 96, 12 floats), not a true
4x4. `Basis` is the 3x3. The real_t-based types (the vectors and matrices) are what change with the engine's
single/double precision; the Variant `int` and `float` are 8 bytes either way, so bit length is a property of
`(type, precision)` only for the vector/matrix family -- refining notes/khr-coverage.md.
