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

# 별도 실행 파일: 웹 서버 없이 5인치 DSI LCD에 그림을 직접 출력한다.
bakery_lcd: main.c Sensor.c Record.c Display.c common.h OutputCtrl.c OutputCtrl.h
	gcc -Wall -DLCD_OUTPUT -o bakery_lcd main.c Sensor.c Record.c Display.c OutputCtrl.c -lwiringPi
