#include <X11/Xlib.h>
#include <stdio.h>
#include <string.h>
#include <X11/keysym.h>
#include <unistd.h>
#include <signal.h>

void spawn(Display *display, char *args[])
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
		execvp(args[0], args);
		_exit(127);
	}
}

void focus_top_window(Display *display, Window root)
{
	Window *children = NULL;
	unsigned int n_children = 0;
	Window root_return;
	Window parent_return;
	if (XQueryTree(display, root, &root_return, &parent_return, &children, &n_children) != 0)
	{
		if (children != NULL)
		{
			for (int i = (int)n_children - 1; i >= 0; i--)
			{
				Window child = children[i];
				XWindowAttributes attrs;
				if (XGetWindowAttributes(display, child, &attrs) != 0 && attrs.map_state == IsViewable && !attrs.override_redirect)
				{
					XSetInputFocus(display, child, RevertToPointerRoot, CurrentTime);
					break;
				}
			}
			XFree(children);
		}
	}
}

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
	KeyCode b_keycode;
	KeyCode g_keycode;
	KeyCode a_keycode;

	display = XOpenDisplay(NULL);
	if (!display)
	{
		return 1;
	}

	signal(SIGCHLD, SIG_IGN);
	XSetErrorHandler(error_handler);

	root = DefaultRootWindow(display);
	return_keycode = XKeysymToKeycode(display, XK_Return);
	b_keycode = XKeysymToKeycode(display, XK_b);
	g_keycode = XKeysymToKeycode(display, XK_g);
	a_keycode = XKeysymToKeycode(display, XK_a);
	prev_keycode = XKeysymToKeycode(display, XK_j);
	next_keycode = XKeysymToKeycode(display, XK_semicolon);
	screen = DefaultScreen(display);
	width = DisplayWidth(display, screen);
	height = DisplayHeight(display, screen);

	XGrabKey(display, return_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, b_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, g_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, a_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, prev_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);
	XGrabKey(display, next_keycode, Mod4Mask, root, False, GrabModeAsync, GrabModeAsync);

	XSelectInput(display, root, SubstructureRedirectMask | SubstructureNotifyMask);
	for (;;)
	{
		XNextEvent(display, &event);
		if (event.type == MapRequest)
		{
			XMoveResizeWindow(display, event.xmaprequest.window, 0, 0, width, height);
			XSetWindowBorderWidth(display, event.xmaprequest.window, 0);
			XMapWindow(display, event.xmaprequest.window);
			XRaiseWindow(display, event.xmaprequest.window);
			focus_top_window(display, root);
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
				spawn(display, (char *[]){ "xterm", NULL });
			}
			else if (event.xkey.keycode == b_keycode)
			{
				spawn(display, (char *[]){ "chromium", NULL });
			}
			else if (event.xkey.keycode == g_keycode)
			{
				spawn(display, (char *[]){ "godot", NULL });
			}
			else if (event.xkey.keycode == a_keycode)
			{
				spawn(display, (char *[]){ "aseprite", NULL });
			}
			else if (event.xkey.keycode == prev_keycode)
			{
				XCirculateSubwindowsDown(display, root);
				focus_top_window(display, root);
			}
			else if (event.xkey.keycode == next_keycode)
			{
				XCirculateSubwindowsUp(display, root);
				focus_top_window(display, root);
			}
		}

		else if (event.type == UnmapNotify)
		{
			focus_top_window(display, root);
		}
	}
	return 0;
}
