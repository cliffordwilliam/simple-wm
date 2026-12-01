#include <X11/Xlib.h>
#include <stdio.h>

int main(void)
{
	Display * display;
	XEvent event;
	display = XOpenDisplay(NULL);
	XSelectInput(display, DefaultRootWindow(display), SubstructureRedirectMask);
	for (;;)
	{
		XNextEvent(display, &event);
		printf("%d\n", event.type);
		if (event.type == MapRequest)
		{
			XMapWindow(display, event.xmaprequest.window);
		}
	}
	return 0;
}
