#pragma once

#include <iostream>
using namespace std;
#include "tester.h"

#define RIGHT 0
#define UP 1
#define LEFT 2
#define DOWN 3

class robot_place;//отрисовщик роботов
class robot;//абстракный робот
class robot_a;//робот тип А
class robot_b;//робои тип Б
class robot_adapter;//общий интерфейс для всех роботов

class robot
{UNDER_TEST
	friend robot_place;
	const int type=0;
protected:
	int x=0;
	int y=0;
	int a=0;
public:
	virtual ~robot(){}
	int angle()const
	{return a;}
};

class robot_a:public robot
{UNDER_TEST
	const int type=1;
public:
	void forward()
	{
		switch(a)
		{
			case RIGHT:
				x++;
			break;
			case UP:
				y++;
			break;
			case LEFT:
				x--;
			break;
			case DOWN:
				y--;
			break;
		}
	}

	void rotate()
	{
		a=(a+1)%4;
	}
};

class robot_b:public robot
{
	int type=-1;
public:
	void right(int r)
	{
		a=RIGHT;
		x+=r;
	}

	void up(int r)
	{
		a=UP;
		y+=r;
	}

	void left(int r)
	{
		a=LEFT;
		x-=r;
	}

	void down(int r)
	{
		a=DOWN;
		y-=r;
	}
};

class robot_place
{
	const int w;
	const int h;
	const int center_x=w/2;
	const int center_y=h/2;
	int view_x=center_x;
	int view_y=center_y;

	static void draw_robot(int a)
	{
		switch(a)
		{
			case LEFT:
				cout<<'<';
			break;

			case RIGHT:
				cout<<'>';
			break;

			case UP:
				cout<<'^';
			break;

			case DOWN:
				cout<<'v';
			break;
		}
	}
public:
	robot_place(int w,int h)
	:
		w(w),h(h)
	{}

	void show(const robot& o)
	{
		for(int j=0;j<h;j++)
		{
			for(int i=0;i<w;i++)
			{
				if(i==0||j==0||i==w-1||j==h-1)
					cout<<'#';
				else
					if(i==o.x+view_x&&j==-o.y+view_y)
						draw_robot(o.a);
					else
						if(i==center_x&&j==center_y)
							cout<<'O';
						else
							cout<<' ';
				cout<<' ';
			}
			cout<<'\n';
		}
		cout<<endl;
	}
};

class robot_adapter
{
	robot* self;

	void move(robot_a* o,int r,int a)
	{
		while(o->angle()!=a)o->rotate();
		for(int i=0;i<r;i++)o->forward();
	}
public:
	robot_adapter(robot* self)
	:
		self(self)
	{}

	void forward()
	{
		if(robot_a*a=dynamic_cast<robot_a*>(self))
			a->forward();
		else
		if(robot_b*b=dynamic_cast<robot_b*>(self))
		{
			switch(b->angle())
			{
				case 0:right(1); break;
				case 1:up(1); break;
				case 2:left(1); break;
				case 3:down(1); break;
			}
		}
	}

	void rotate()
	{
		if(robot_a*a=dynamic_cast<robot_a*>(self))
			a->rotate();
		else
		if(robot_b*b=dynamic_cast<robot_b*>(self))
		{
			switch(b->angle())
			{
				case 3:right(0); break;
				case 0:up(0); break;
				case 1:left(0); break;
				case 2:down(0); break;
			} 
		}
	}

	void right(int r)
	{
		if(robot_b*b=dynamic_cast<robot_b*>(self))
			b->right(r);
		else
		if(robot_a*a=dynamic_cast<robot_a*>(self))
			move(a,r,0);
	}

	void up(int r)
	{
		if(robot_b*b=dynamic_cast<robot_b*>(self))
			b->up(r);
		else
		if(robot_a*a=dynamic_cast<robot_a*>(self))
			move(a,r,1);
	}

	void left(int r)
	{
		if(robot_b*b=dynamic_cast<robot_b*>(self))
			b->left(r);
		else
		if(robot_a*a=dynamic_cast<robot_a*>(self))
			move(a,r,2);
	}

	void down(int r)
	{
		if(robot_b*b=dynamic_cast<robot_b*>(self))
			b->down(r);
		else
		if(robot_a*a=dynamic_cast<robot_a*>(self))
			move(a,r,3);
	}
};

TEST_REGISTER([]()
{
	robot_a a;
	a.forward();
	a.rotate();
	a.forward();

	cout<<a.type;

}
,test)