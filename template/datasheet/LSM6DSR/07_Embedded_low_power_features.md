## 2 Embedded low-power features

The LSM6DSR has been designed to be fully compliant with Android, featuring the following on-chip functions:

-  9 bytes data buffering, data can be compressed two or three times
- -100% efficiency with flexible configurations and partitioning
- -Possibility to store timestamp
-  Event-detection interrupts (fully configurable):
- -Free-fall
- -Wakeup
- -6D orientation
- -Click and double-click sensing
- -Activity/inactivity recognition
- -Stationary/Motion detection
-  Specific IP blocks with negligible power consumption and high-performance:
- -Pedometer functions: step detector and step counters
- -Tilt
- -Significant Motion Detection
- -Finite State Machine (FSM) for accelerometer, gyroscope, and external sensors
-  Sensor hub
- -Up to 6 total sensors: 2 internal (accelerometer and gyroscope) and 4 external sensors
-  S4S data rate synchronization with external trigger for reduced sensor access and enhanced fusion

![Image](datasheet/LSM6DSR_artifacts/image_000020_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 2.1 Tilt detection

The tilt function helps to detect activity change and has been implemented in hardware using only the accelerometer to achieve targets of both ultra-low power consumption and robustness during the short duration of dynamic accelerations.

The tilt function is based on a trigger of an event each time the device's tilt changes and can be used with different scenarios, for example:

- a) Triggers when phone is in a front pants pocket and the user goes from sitting to standing or standing to sitting;
- b) Doesn't trigger when phone is in a front pants pocket and the user is walking, running or going upstairs.

## 2.2 Significant Motion Detection

The Significant Motion Detection (SMD) function generates an interrupt when a 'significant motion', that could be due to a change in user location, is detected. In the LSM6DSR device this function has been implemented in hardware using only the accelerometer.

SMD functionality can be used in location-based applications in order to receive a notification indicating when the user is changing location.

## 2.3 Finite State Machine

The LSM6DSR can be configured to generate interrupt signals activated by user-defined motion patterns. To do this, up to 16 embedded finite state machines can be programmed independently for motion detection such as glance gestures, absolute wrist tilt, shake and double-shake detection.

## Definition of Finite State Machine

A state machine is a mathematical abstraction used to design logic connections. It is a behavioral model composed of a finite number of states and transitions between states, similar to a flow chart in which one can inspect the way logic runs when certain conditions are met. The state machine begins with a start state, goes to different states through transitions dependent on the inputs, and can finally end in a specific state (called stop state). The current state is determined by the past states of the system. Figure 1: Generic state machine shows a generic state machine.

![Image](datasheet/LSM6DSR_artifacts/image_000021_d3a78482f3b3773c1edb6ff9da0ada83db075bdfdda29659c8727e75a825d486.png)

166

Figure 1. Generic state machine

![Image](datasheet/LSM6DSR_artifacts/image_000022_1c61b9b48922ef5fb2ffafcf3dff225473715139e6e49f80dbf8486b08a8c5d8.png)

## Finite State Machine in the LSM6DSR

The LSM6DSR works as a combo accelerometer-gyroscope sensor, generating acceleration and angular rate output data. It is also possible to connect an external sensor (magnetometer) by using the Sensor Hub feature (Mode 2). These data can be used as input of up to 16 programs in the embedded Finite State Machine ( Figure 2: State machine in the LSM6DSR ).

All 16 finite state machines are independent: each one has its dedicated memory area and it is independently executed. An interrupt is generated when the end state is reached or when some specific command is performed.

Figure 2. State machine in the LSM6DSR

![Image](datasheet/LSM6DSR_artifacts/image_000023_22e75d45b17d56d05afcffb62c8e7c538dbf06ffe758dc03b0407293bc875124.png)

![Image](datasheet/LSM6DSR_artifacts/image_000024_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

