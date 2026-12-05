#pragma once

#include <glad/glad.h>   

#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>

#include <IWindow.h>
#include <vector>
#include <string>

class Window : public IWindow
{

public:

	GLFWwindow* m_window;
	int m_width, m_height;

	std::string m_typedBuffer;
	int m_mouseX, m_mouseY;
	bool m_lastKeyDown[255];
	bool m_currentKeyDown[255];
	bool m_mouseButton[3];
	bool m_lastMouseButton[3];


	Window();

	void propDecoration(bool b);
	void propFullScreen(bool b);
	void propWindowSize(int width, int height);
	void openWindow();

	void poolEvents();
	void swapBuffers();
	bool isClose();
	void drawBuffer(unsigned char* pixels);

	int getWidth() override;
	int getHeight() override;

	bool isMouseLeftClick() override;
	bool isMouseRightClick() override;

	int getMouseX() override;
	int getMouseY() override;

	void setWindowPos(int x, int y) override;

	 int getWindowPosX() override;
	 int getWindowPosY() override;

	 std::string getTypeBuffer() ;
	 void clearTypeBuffer() ;
	 void destroy();

};