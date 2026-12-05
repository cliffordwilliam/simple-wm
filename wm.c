#include <X11/Xlib.h>
#include <stdio.h>
#include <string.h>
#include <X11/keysym.h>

int main(void)
{
	Display * display;
	XEvent event;
	int screen;
	unsigned int width;
	unsigned int height;
	Window root;
	KeyCode tab_keycode;

	display = XOpenDisplay(NULL);
	if (!display)
	{
		return 1;
	}

	root = DefaultRootWindow(display);
	tab_keycode = XKeysymToKeycode(display, XK_Tab);
	screen = DefaultScreen(display);
	width = DisplayWidth(display, screen);
	height = DisplayHeight(display, screen);

	XGrabKey(display, tab_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, tab_keycode, Mod4Mask | ShiftMask, root, False, GrabModeAsync, GrabModeAsync);

	XSelectInput(display, root, SubstructureRedirectMask);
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

		else if (event.type == KeyPress)
		{
			printf("%u\n", event.xkey.state);
			bool shift_pressed = (event.xkey.state & ShiftMask) != 0;
			printf("Pressed: %u\n", event.xkey.keycode);
			printf("Shift Pressed: %u\n", shift_pressed);
			if (shift_pressed)
			{
				XCirculateSubwindowsDown(display, root);
			}
			else
			{
				XCirculateSubwindowsUp(display, root);
			}
		}
	}
	return 0;
}
