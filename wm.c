#include <X11/Xlib.h>
#include <stdio.h>
#include <string.h>
#include <X11/keysym.h>
#include <unistd.h>
#include <signal.h>

int error_handler(Display *display, XErrorEvent *error)
{
	(void)display;
	fprintf(stderr, "Error Code: %d\n", error->error_code);
	fprintf(stderr, "Request Code: %d\n", error->request_code);
	return 0;
}

int main(void)
{
	Display * display;
	XEvent event;
	int screen;
	unsigned int width;
	unsigned int height;
	Window root;
	KeyCode prev_keycode;
	KeyCode next_keycode;
	KeyCode return_keycode;

	display = XOpenDisplay(NULL);
	if (!display)
	{
		return 1;
	}

	signal(SIGCHLD, SIG_IGN);
	XSetErrorHandler(error_handler);

	root = DefaultRootWindow(display);
	return_keycode = XKeysymToKeycode(display, XK_Return);
	prev_keycode = XKeysymToKeycode(display, XK_j);
	next_keycode = XKeysymToKeycode(display, XK_semicolon);
	screen = DefaultScreen(display);
	width = DisplayWidth(display, screen);
	height = DisplayHeight(display, screen);

	XGrabKey(display, return_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, prev_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, next_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);

	XSelectInput(display, root, SubstructureRedirectMask);
	for (;;)
	{
		XNextEvent(display, &event);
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
			if (event.xkey.keycode == return_keycode)
			{
				pid_t pid = fork();
				if (pid == -1)
				{
					fprintf(stderr, "Fork failed\n");
				}
				else if (pid == 0)
				{
					signal(SIGCHLD, SIG_DFL);
					setsid();
					close(ConnectionNumber(display));
					char *args[] = { "xterm", NULL };
					execvp(args[0], args);
					_exit(127);
				}
			}
			else if (event.xkey.keycode == prev_keycode)
			{
				XCirculateSubwindowsDown(display, root);
			}
			else if (event.xkey.keycode == next_keycode)
			{
				XCirculateSubwindowsUp(display, root);
			}
		}
	}
	return 0;
}
