#include "robot.h"

#define DEMO_A 1

#ifdef DEMO_A
	#define ROBOT_TYPE robot_a
#else
	#define ROBOT_TYPE robot_b
#endif

void demo3()
{
	run_tests();

	cout<<"demo 3:"<<endl;

	robot_place place(9,9);

	ROBOT_TYPE rob;
	robot_adapter adapted(&rob);
		place.show(rob);

		adapted.forward();
		adapted.rotate();
		adapted.forward();
		place.show(rob);

		adapted.left(3);
		place.show(rob);
}