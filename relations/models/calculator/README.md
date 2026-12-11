# Calculator

Calculator is an interactive glTF sample that uses KHR_interactivity,
KHR_node_selectability and KHR_texture_transform. Select a key to type a
number; the display shows the result.

Calculator.gltf and Calculator.bin come unchanged from
[needle-tools/glTF-Test-Assets-Interactivity](https://github.com/needle-tools/glTF-Test-Assets-Interactivity/tree/main/Models/Calculator/glTF).
Needle donated the model for glTF testing. The model is licensed under the
[Creative Commons Attribution 4.0 International License](https://creativecommons.org/licenses/by/4.0/).

calculator.vsrel is the same behavior in vsrel: 277 nodes where the model's
own graph has 639. The pages workflow checks with tools/same_behavior.py that
the program and the model's graph end with the same display and key positions
on 100 random sequences of key selections.

calculator.vsrel needs the tick runtime: a selected key goes down at once and
comes back up after 0.1 s counted in `on tick:`, which runs on the tick event
that the resident runtime sends 64 times a second (vsrel_diagrams' run sends it
the same way). An engine that does not send the tick event leaves a key down
until the next key is pressed; the digits and the display do not depend on it.
