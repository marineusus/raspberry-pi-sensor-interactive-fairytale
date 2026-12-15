bakery: main.o Sensor.o Record.o OutputCtrl.o
	gcc -o bakery main.o Sensor.o Record.o OutputCtrl.o -lwiringPi

main.o: main.c common.h
	gcc -Wall -c main.c

Sensor.o: Sensor.c common.h OutputCtrl.h
	gcc -Wall -c Sensor.c

Record.o: Record.c common.h
	gcc -Wall -c Record.c

OutputCtrl.o: OutputCtrl.c OutputCtrl.h
	gcc -Wall -c OutputCtrl.c

sensor_test: SensorTest.c OutputCtrl.c OutputCtrl.h
	gcc -Wall -o sensor_test SensorTest.c OutputCtrl.c -lwiringPi
