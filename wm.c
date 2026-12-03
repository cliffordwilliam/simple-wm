#include <X11/Xlib.h>
#include <stdio.h>

int main(void)
{
	Display * display;
	XEvent event;
	int screen;
	unsigned int width;
	unsigned int height;

	display = XOpenDisplay(NULL);
	if (!display)
	{
		return 1;
	}

	screen = DefaultScreen(display);
	width = DisplayWidth(display, screen);
	height = DisplayHeight(display, screen);

	XSelectInput(display, DefaultRootWindow(display), SubstructureRedirectMask);
	for (;;)
	{
		XNextEvent(display, &event);
		printf("%d\n", event.type);
		if (event.type == MapRequest)
		{
			XMoveResizeWindow(display, event.xmaprequest.window, 0, 0, width, height);
			XMapWindow(display, event.xmaprequest.window);
		}
	}
	return 0;
}
