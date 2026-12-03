#include <X11/Xlib.h>
#include <stdio.h>
#include <string.h>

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
			XSetWindowBorderWidth(display, event.xmaprequest.window, 0);
			XMapWindow(display, event.xmaprequest.window);
		}

		else if (event.type == ConfigureRequest)
		{
			XEvent conf_ev;
			memset(&conf_ev, 0, sizeof(conf_ev));
			conf_ev.type = ConfigureNotify;
			conf_ev.xconfigure.event = event.xconfigurerequest.window;
			conf_ev.xconfigure.window = event.xconfigurerequest.window;
			conf_ev.xconfigure.x = 0;
			conf_ev.xconfigure.y = 0;
			conf_ev.xconfigure.width = width;
			conf_ev.xconfigure.height = height;
			conf_ev.xconfigure.border_width = event.xconfigurerequest.border_width;

			XSendEvent(display, event.xconfigurerequest.window, False, StructureNotifyMask, &conf_ev);
		}
	}
	return 0;
}
