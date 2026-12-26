# Vertical control of a twin-rotor drone rig

**My contribution** · I helped write the Arduino firmware and participated in experiments on a three-degree-of-freedom twin-rotor test rig at USTO-MB. This was a collaborative project. Rania Louahala and Farah Meddebeur documented the project and the shared sketch in their 2025 master’s thesis on vertical control of a TRMS-3DOF helicopter.

## How can a controller use angular velocity when its sensor measures angle?

The vertical loop combines an encoder measurement with an estimate of angular rate. The observer uses the previous motor command to predict motion and the difference between the measured and estimated angle to correct that prediction. The feedback law uses both signals, plus accumulated tracking error, to command the motors.

[Open the original firmware](firmware/drone/drone.ino) · [Observer and feedback](firmware/drone/drone.ino#L84-L156) · [Motor outputs and timing](firmware/drone/drone.ino#L158-L189)

| Stage | What to trace in the sketch |
| --- | --- |
| [Encoder interrupts](firmware/drone/drone.ino#L185) | Channel A triggers an interrupt. The relative states of A and B set the sign of each 360° / 1,230 increment. |
| [Time base](firmware/drone/drone.ino#L175) | Timer 1 uses a compare value of 2,499 and a prescaler of 64. At 16 MHz this gives a nominal 10 ms interval. |
| [State estimation](firmware/drone/drone.ino#L90-L98) | The code subtracts a 30° offset, converts to radians and updates two estimated states using the stored derivatives. |
| [Feedback](firmware/drone/drone.ino#L123-L153) | The controller uses the measured angle, estimated rate and an integral term limited to ±7. The underlying accumulator can continue to grow. |
| [Actuation](firmware/drone/drone.ino#L158-L173) | Timer 4 drives two PWM outputs. The vertical command contributes equally to both. The horizontal input stays at zero in this version. |

## What the experiment records

The [serial output](firmware/drone/drone.ino#L75-L82) sends the offset-corrected angle and reference in degrees. Following the assignments matters here. The program constructs a ramp, then sets the reference to zero immediately before computing the error. This version therefore regulates a fixed reference. The archive contains the firmware only. Settling time and tracking accuracy would require the corresponding bench traces.

## Revision notes

This is an unchanged development copy for code review. The first line has a single leading slash, and both observer equations use L1 although the sketch declares L2. Check those details against the intended controller before compiling. The firmware writes directly to AVR timer registers and starts the motor outputs during setup. Keep actuators disconnected during inspection.

---

[Taha Souhail Haddaoui](https://github.com/tahahdsouhail) · [Research portfolio](https://tahahdsouhail.github.io/research/#drone) · [Academic CV](https://tahahdsouhail.github.io/research/Haddaoui_Research_CV.pdf)
