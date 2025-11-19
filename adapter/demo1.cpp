#include "robot.h"

void demo1()
{
	cout<<"demo 1:"<<endl;

	robot_place place(9,9);

	robot_a rob;
		place.show(rob);

		rob.forward();
		place.show(rob);

		rob.rotate();
		place.show(rob);

		rob.forward();
		rob.forward();
		rob.forward();
		place.show(rob);
}