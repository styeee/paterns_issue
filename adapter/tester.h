#pragma once

#ifndef NDEBUG

#include <vector>
#include <functional>
#include <iostream>

#define private public;
#define protected public;

class tester
{
	static inline std::vector<std::function<void()>> self;
	static inline std::vector<const char*> names;
	tester(){};
public:
	static auto add(std::function<void()>&& f,const char* name="")
	{
		self.push_back(f);
		names.push_back(name);
		return self.begin();
	}

	static void test()
	{
		for(size_t i=0;i<self.size();i++)
			try{self[i]();}
			catch(const std::exception& e)
			{
				std::cerr
					<<"TEST "
					<<names[i]
					<<" FAILED:"
					<<e.what()
					<<std::endl;
				exit(i);
			}
	}
};

inline void run_tests(){tester::test();}
#define TEST_REGISTER(f,n) inline auto test_##n=tester::add(f,#n);

#else
	#define UNDER_TEST
	inline void run_tests(){}
	#define TEST_REGISTER(f,n)
#endif