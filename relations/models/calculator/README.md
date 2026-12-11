# Calculator

Calculator is an interactive glTF sample that uses KHR_interactivity,
KHR_node_selectability and KHR_texture_transform. Select a key to type a
number; the display shows the result.

Calculator.gltf and Calculator.bin come unchanged from
[needle-tools/glTF-Test-Assets-Interactivity](https://github.com/needle-tools/glTF-Test-Assets-Interactivity/tree/main/Models/Calculator/glTF).
Needle donated the model for glTF testing. The model is licensed under the
[Creative Commons Attribution 4.0 International License](https://creativecommons.org/licenses/by/4.0/).

calculator.vsrel is each key's press converted from the model's own graph:
selecting a key sets its translation 0.012 lower, waits 0.1 s and sets it back.
The pages workflow checks with tools/same_behavior.py that the program leaves
the keys where the model's graph leaves them on 100 random timed sequences of
key selections.
