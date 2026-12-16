-Wi-Fi Based Distance Monitoring System-

This project is built using an ESP32 and an HC-SR04 ultrasonic sensor to measure distance and send the readings to ThingSpeak using Wi-Fi.

I also worked on handling Wi-Fi disconnections. When the connection is lost, the ESP32 stores the readings temporarily and uploads them once Wi-Fi is connected again.

Components Used :

ESP32 DevKit V1

HC-SR04 ultrasonic sensor

Breadboard and jumper wires

USB cable for power.

How the Project Works :

The ultrasonic sensor measures the distance.

The ESP32 reads the sensor values.

The readings are sent to ThingSpeak through Wi-Fi.

The ThingSpeak dashboard displays the readings in a graph.

If Wi-Fi disconnects, the readings are stored in a buffer.

Once Wi-Fi reconnects, the stored readings are uploaded.

Features :

Distance measurement

Wi-Fi connectivity

ThingSpeak dashboard

Automatic Wi-Fi reconnection

Offline reading storage.

Power and Reliability :

The ESP32 is powered through USB, and the sensor gets power from the board.

Even if Wi-Fi disconnects, the sensor continues taking readings. Up to 10 readings can be stored temporarily and uploaded after reconnection.

The stored readings are kept in RAM, so they will be lost if the ESP32 restarts or loses power.

Security :

The public code does not contain my private Wi-Fi password or ThingSpeak API key. These need to be added privately before running the project.

Folder Details :

firmware – ESP32 code

evidence – Screenshots and hardware photos

system-diagram – Project architecture diagram.

How to Run :

Open the code in Arduino IDE or Wokwi.

Connect the HC-SR04 sensor to the ESP32.

Add your Wi-Fi details and ThingSpeak API key privately.

Upload and run the code.

Open the ThingSpeak channel to see the distance readings.

Tools Used :

Arduino C++

ESP32

ThingSpeak

Wokwi

GitHub.
