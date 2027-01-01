# Line-following robot that clears its own path

An Arduino robot that follows a black line. When something blocks the way, it stops, picks the object up with an electromagnet, moves it off the line and carries on.

Team project for MS 101 at IIT Bombay (December 2022 to April 2023), by Ashmit Kumar, Aditya Changal, Siddhi Deshpande, Tejas Wandile, Rutvik Rathva and Rohan Kumar. I made the CAD models of the chassis, sensor holder and pulley, helped debug the line-following code, and built the pulley circuit with Rohan.

## How it works

1. **Follow:** two infrared sensors watch the line. If one of them sees it, the robot turns toward that side.
2. **Detect:** an ultrasonic sensor checks for anything within 15 cm.
3. **Clear:** the robot stops, a servo swings the arm out, a pulley lowers the electromagnet, and the arm swings back with the object.
4. **Resume:** if the path is clear, it goes back to following the line.

The electromagnet only lifts magnetic objects.

## Parts

| Part | Used for |
|---|---|
| Arduino Uno | Control |
| 4 geared motors (100 RPM) and L298 driver | Wheels |
| 2 infrared sensors | Finding the line |
| Ultrasonic sensor | Finding obstacles |
| Servo motor | Swinging the arm |
| Geared motor and L293D driver | Pulley |
| Electromagnet | Picking up the object |

The chassis, sensor holders and pulley were designed in Fusion 360 and 3D printed. The parts we bought cost about 980 rupees.

## Run it

1. Install the `NewPing` and `Servo` libraries in the Arduino IDE.
2. Wire the parts to the pins listed at the top of the sketch.
3. Upload `line_follower/line_follower.ino` to an Arduino Uno.

## Files

| File | What it is |
|---|---|
| `line_follower/line_follower.ino` | Code that runs on the robot |
| `docs/report.pdf` | Report |
