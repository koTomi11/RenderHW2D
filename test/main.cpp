#include <iostream>

#include <Window.h>
#include <Render.h>

int main()
{

	Window w;
	w.propFullScreen(true);
	w.openWindow();

	Render r;
	r.initalize(900, 700);

	int font1 = r.loadFont("fonts/static/Montserrat-Black.ttf", 10); 
	int font2 = r.loadFont("fonts/static/Montserrat-Regular.ttf", 36);
	
	r.setFont(font2);
	

	while (!w.isClose())
	{

		w.poolEvents();


		r.endFrame();

		w.swapBuffers();

	}


	return 0;
}