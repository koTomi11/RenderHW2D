#include <iostream>

#include <Window.h>
#include <Render.h>

int main()
{

	Window w(900, 700);

	Render r;
	r.initalize(900, 700);

	int font1 = r.loadFont("fonts/static/Montserrat-Black.ttf", 10); 
	int font2 = r.loadFont("fonts/static/Montserrat-Regular.ttf", 36);
	
	r.setFont(font2);

	int s = r.getStringLength("kurvafaszbageci faszb kegci kruva");
	

	while (!w.isClose())
	{

		w.poolEvent();

		

		r.setColor(50, 100, 80);
		r.fillRect(10, 150, 300, 100);


		r.setColor(100, 200, 10);
		r.fillRect(50, 50, 50, 50);

		r.drawString(10, 200, "kurvafaszbageci faszb kegci kruva");
		r.fillRect(10 + s, 150, 2, 20);

		r.endFrame();

		w.swapBuffers();

	}


	return 0;
}