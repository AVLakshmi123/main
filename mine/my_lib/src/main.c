#include<stdio.h>
#include <zephyr/kernel.h>

#include"add.h"

int main()
{
	printf("main executes:\n");
	int a=10,b=20;
	printf("add of given num:%d\n",add(a,b));

}
