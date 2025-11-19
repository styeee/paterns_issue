#include "robot.h"

void demo2()
{
	cout<<"demo 2:"<<endl;

	robot_place place(9,9);

	robot_b rob;
		place.show(rob);

		rob.left(3);
		rob.down(2);
		place.show(rob);

		rob.right(1);
		place.show(rob);
}