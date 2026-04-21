项目架构与`OpenGL_FinalProject`相同：

相较于LearnOpenGL网站的关键改进：

1. 渲染循环中每帧读取当前窗口的宽与高，重新计算透视投影矩阵，防止因窗口拉伸而导致渲染画面变形
    ```cpp
    static int fbwidth = 1, fbheight = 1;
    glfwGetFramebufferSize(window, &fbwidth, &fbheight);
    if(fbheight == 0) fbheight = 1;

    glm::mat4 projection = 
        glm::perspective(glm::radians(cam.Zoom),
                        static_cast<float>(fbwidth) / static_cast<float>(fbheight),
                        // 应该在每帧渲染时重复计算framebuffer size
                        0.1f, // 最邻近
                        100.0f
                        );
    ```
2. 摄像机视角变换逻辑改成**按下鼠标左键 + 拖动**模式：  
否则，`glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED)`这行代码会捕捉光标并隐藏  
因此删除该代码并添加以下逻辑
    ```cpp
    void mouse_button_callback(GLFWwindow* window, int button, int action, int mods){
        // 改换成“鼠标左键点击 + 拖动屏幕”模式
        // 只处理鼠标左键
        if (button != GLFW_MOUSE_BUTTON_LEFT)
            return;

        if (action == GLFW_PRESS) {
            // 没在ImGui面板上进行鼠标操作，则进入拖拽旋转模式
            g_CameraAvailable = true;
            firstMouse = true; // 新一轮拖拽，从当前点开始算偏移 
        }
        else if (action == GLFW_RELEASE) {
            g_CameraAvailable = false;
        }

    }
    void mouse_callback(GLFWwindow* window, double xposIn, double yposIn){
        // Details Omitted...
        if (!g_CameraAvailable){
            // 必须在按下鼠标左键之时才能拖动屏幕
            return;
        }
        // Details Omitted...
    }
    ```
    注册一个鼠标按键的回调函数，并通过全局布尔变量`g_CameraAvailable`控制`mouse_callback`函数内摄像机视角变换是否被允许。
> To be continued...
