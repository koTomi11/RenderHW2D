#include <Window.h>
#include <iostream>
#include <cstring>


void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	Window* w = static_cast<Window*>(glfwGetWindowUserPointer(window));
	switch (action)
	{
	case GLFW_PRESS:   w->m_currentKeyDown[key] = true; break;
	case GLFW_RELEASE:  w->m_currentKeyDown[key] = false; break;
	}

}


void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
	Window* w = static_cast<Window*>(glfwGetWindowUserPointer(window));
	w->m_mouseX = (int)xpos;
	w->m_mouseY = (int)ypos;

}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{

	Window* w = static_cast<Window*>(glfwGetWindowUserPointer(window));

	switch (action)
	{
	case GLFW_PRESS:   w->m_mouseButton[button] = true; break;
	case GLFW_RELEASE:  w->m_mouseButton[button] = false; break;
	}
}

void character_callback(GLFWwindow* window, unsigned int codepoint)
{

	Window* w = static_cast<Window*>(glfwGetWindowUserPointer(window));
	w->m_typedBuffer.push_back((char)codepoint);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	Window* w = static_cast<Window*>(glfwGetWindowUserPointer(window));
}

void drop_callback(GLFWwindow* window, int count, const char** paths)
{

	Window* w = static_cast<Window*>(glfwGetWindowUserPointer(window));
	std::cout << "Behuzott elemek szama: " << count << std::endl;

	for (int i = 0; i < count; i++)
	{
		// A paths[i] tartalmazza a teljes eleresi utat (pl. "C:\\Users\\Nev\\kep.png")
		std::cout << "  [" << i << "]: " << paths[i] << std::endl;
	}
}

void Window::propDecoration(bool b)
{
	glfwWindowHint(GLFW_DECORATED, b ? GLFW_TRUE : GLFW_FALSE);
}

void Window::propFullScreen(bool b)
{
	glfwWindowHint(GLFW_MAXIMIZED, b ? GLFW_TRUE : GLFW_FALSE);
}

void Window::propWindowSize(int width, int height)
{
	m_width = width; m_height = height;
}

void Window::openWindow()
{

	memset(m_mouseButton, 0, 3);
	memset(m_currentKeyDown, 0, 255);

	m_window = glfwCreateWindow(500, 300, "OpenGL + GLAD Teszt", NULL, NULL);
	if (!m_window) {
		std::cerr << "Nem sikerült létrehozni a GLFW ablakot!" << std::endl;
		glfwTerminate();

	}
	glfwSetWindowUserPointer(m_window, this);

	glfwSetKeyCallback(m_window, key_callback);
	glfwSetCursorPosCallback(m_window, cursor_position_callback);
	glfwSetMouseButtonCallback(m_window, mouse_button_callback);
	glfwSetCharCallback(m_window, character_callback);
	glfwSetScrollCallback(m_window, scroll_callback);
	glfwSetDropCallback(m_window, drop_callback);

	glfwMakeContextCurrent(m_window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Nem sikerült inicializálni a GLAD-et!" << std::endl;
		glfwTerminate();

	}

	glViewport(0, 0, getWidth(), getHeight());
}

Window::Window()
{

	m_width = 900;
	m_height = 700;

	if (!glfwInit()) {
		std::cerr << "Nem sikerült inicializálni a GLFW-t!" << std::endl;

	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	

}

bool Window::isMouseLeftClick()
{
	return m_mouseButton[0];
}

bool Window::isMouseRightClick()
{
	return m_mouseButton[1];
}

int Window::getMouseX()
{
	double curX, curY;
	glfwGetCursorPos(m_window, &curX, &curY);
	return curX;
}

int Window::getMouseY()
{
	double curX, curY;
	glfwGetCursorPos(m_window, &curX, &curY);
	return curY;
}

void Window::poolEvents()
{
	glfwPollEvents();
}

void Window::swapBuffers()
{
	glfwSwapBuffers(m_window);
}

bool Window::isClose()
{
	return glfwWindowShouldClose(m_window);
}

void Window::drawBuffer(unsigned char* pixels)
{
	//glRasterPos2f(-1, -1);
	//glDrawPixels(m_width, m_height, GL_RGB, GL_UNSIGNED_BYTE, pixels);
}

int Window::getWidth()
{
	int width, height;
	glfwGetWindowSize(m_window, &width, &height);
	return width;
}

int Window::getHeight()
{
	int width, height;
	glfwGetWindowSize(m_window, &width, &height);
	return height;
}

void Window::setWindowPos(int x, int y)
{
	glfwSetWindowPos(m_window, x, y);
}

int Window::getWindowPosX()
{
	int x, y;
	glfwGetWindowPos(m_window, &x, &y);
	return x;
}
int Window::getWindowPosY()
{
	int x, y;
	glfwGetWindowPos(m_window, &x, &y);
	return y;
}

std::string Window::getTypeBuffer()
{
	return m_typedBuffer;
}

void Window::clearTypeBuffer()
{
	m_typedBuffer.clear();
}

void Window::destroy()
{
	glfwDestroyWindow(m_window);
}