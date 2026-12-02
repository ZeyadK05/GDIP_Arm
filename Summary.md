This is a quick explanation of how both codes interact and what they do.

To make it simple the Controller_Remote is an ESP32 talking to the second ESP32 sending it data inputs from the Joysticks, the signals are
sent using ESP-NOW communication.

The receiver then filters the inputs and outputs them into the servo motors with a PMW signal.

Recording functions are simple they record your input and repeat the process as many times as needed.
