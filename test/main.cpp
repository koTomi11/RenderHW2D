#include <iostream>

#include <Window.h>
#include <Render.h>

int main()
{

	Window w(300, 300);

	Render r;
	r.initalize(300, 300);
	

	while (!w.isClose())
	{

		w.poolEvent();

		r.setColor(100, 200, 10);
		r.fillRect(50, 50, 50, 50);

		r.endFrame();

		w.swapBuffers();

	}


	return 0;
}