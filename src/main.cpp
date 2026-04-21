#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "model.h"
#include "shader.h"
#include "camera.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

void processInput(GLFWwindow *window);
// 处理用户键入
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
// 窗口大小的回调函数
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
// 用户鼠标按键的回调函数
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
// 鼠标滚轮回调函数
GLuint loadTexture(const char* path, bool gammaCorrection);
// 加载纹理的函数
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
// 鼠标[位置移动]的回调函数

// settings
const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 1000;
bool gammaEnabled = false;
bool gammaKeyPressed = false;

// 摄像机系统
Camera cam(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = static_cast<float>(SCR_WIDTH / 2.0);
float lastY = static_cast<float>(SCR_HEIGHT / 2.0);
bool firstMouse = true;
bool g_CameraAvailable = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;


int main(void){
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL){
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    // 回调函数注册
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetScrollCallback(window, scroll_callback);
    // 鼠标滚轮的回调注册

    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    // 如果取消注释这一行代码，则会在运行程序之时隐藏鼠标显示

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Model Test_Model("media/Model/Cottage/cottage_obj.obj");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
    // 启用颜色混合

    // 构建并编译着色器
    Shader gammashader("","");
    // TODO: 着色器算法理解

    float planeVertices[] = {
        // positions            // normals         // texcoords
         10.0f, -0.5f,  10.0f,  0.0f, 1.0f, 0.0f,  10.0f,  0.0f,
        -10.0f, -0.5f,  10.0f,  0.0f, 1.0f, 0.0f,   0.0f,  0.0f,
        -10.0f, -0.5f, -10.0f,  0.0f, 1.0f, 0.0f,   0.0f, 10.0f,

         10.0f, -0.5f,  10.0f,  0.0f, 1.0f, 0.0f,  10.0f,  0.0f,
        -10.0f, -0.5f, -10.0f,  0.0f, 1.0f, 0.0f,   0.0f, 10.0f,
         10.0f, -0.5f, -10.0f,  0.0f, 1.0f, 0.0f,  10.0f, 10.0f
    };
    GLuint planeVAO, planeVBO;
    // 顶点数据创建并配置VAO/VBO
    glGenVertexArrays(1, &planeVAO);
    glGenBuffers(1, &planeVBO);
    // 生成VAO, VBO 储存ID至无符号整型变量中
    glBindVertexArray(planeVAO);
    // 绑定VAO，从这一行开始的上下文对于顶点属性设置都会记录进这个VAO中
    glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
    glBufferData(GL_ARRAY_BUFFER,          // 顶点数据缓冲
                 sizeof(planeVertices),    // 数据总字节数
                 planeVertices,            // 原始数组地址
                 GL_STATIC_DRAW            // 基本不会更改的数据形式，仅用于渲染
                );
    // 传输需要绘制的顶点数据至GPU中
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // 顶点属性部分[3个属性：位置 + 法线 + 纹理坐标]
    glBindVertexArray(0);
    // 解绑VAO

    // 加载纹理
    GLuint floorTexture = loadTexture("", false);
    GLuint floorTextureGammaCorrected = loadTexture("", true);
    // TODO：纹理

    // 着色器配置
    gammashader.use();
    gammashader.setInt("floorTexture", 0);

    glm::vec3 lightPositions[] = {
        glm::vec3(-3.0f, 0.0f, 0.0f),
        glm::vec3(-1.0f, 0.0f, 0.0f),
        glm::vec3 (1.0f, 0.0f, 0.0f),
        glm::vec3 (3.0f, 0.0f, 0.0f)
    };
    glm::vec3 lightColors[] = {
        glm::vec3(0.25),
        glm::vec3(0.50),
        glm::vec3(0.75),
        glm::vec3(1.00)
    };

    while(!glfwWindowShouldClose(window)){
        // 渲染循环
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // 清除颜色与深度缓冲
        gammashader.use();
        static int fbwidth = 1, fbheight = 1;
        glfwGetFramebufferSize(window, &fbwidth, &fbheight);
        if(fbheight == 0) fbheight = 1;

        glm::mat4 projection = glm::perspective(glm::radians(cam.Zoom),
                                                static_cast<float>(fbwidth) / static_cast<float>(fbheight),
                                                // 应该在每帧渲染时重复计算framebuffer size
                                                0.1f, // 最邻近
                                                100.0f
                                                );
        glm::mat4 view = cam.GetViewMatrix();
        gammashader.setMat4("projection", projection);
        gammashader.setMat4("view", view);
        // 传递光源Uniform变量参数
        glUniform3fv(glGetUniformLocation(gammashader.ID, "lightPositions"), 4, &lightPositions[0][0]);
        // 传递Vec3数组，就不直接用glUniform的封装版本了
        glUniform3fv(glGetUniformLocation(gammashader.ID, "lightColors"), 4, &lightColors[0][0]);
        gammashader.setVec3("viewPos", cam.Position);
        // 封装版本

        gammashader.setInt("gamma", gammaEnabled);
        // 实际上是布尔值

        glBindVertexArray(planeVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, gammaEnabled ? floorTextureGammaCorrected : floorTexture);
        // 是否开启gamma矫正
        // TODO: 探寻底层运行机制，是绑定了不同的着色器程序(GLSL) 还是程序内用参数进行控制？
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // std::cout << (gammaEnabled ? "Gamma enabled" : "Gamma disabled") << std::endl;
        // 建议注释：否则控制台要被刷爆了

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &planeVAO);
    glDeleteBuffers(1, &planeVBO);

    glfwTerminate();
    return 0;
}


// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window){
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !gammaKeyPressed){
        gammaEnabled = !gammaEnabled;
        gammaKeyPressed = true;
        // Gamma矫正状态切换，此时可以打印信息
        std::cout << (gammaEnabled ? "Gamma enabled" : "Gamma disabled") << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE){
        // 鼠标抬起时
        gammaKeyPressed = false;
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cam.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cam.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cam.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cam.ProcessKeyboard(RIGHT, deltaTime);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}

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
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (!g_CameraAvailable){
        // 必须在按下鼠标左键之时才能拖动屏幕
        return;
    }

    if (firstMouse){
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    cam.ProcessMouseMovement(xoffset, yoffset);
}

GLuint loadTexture(char const * path, bool gammaCorrection){
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum internalFormat;
        GLenum dataFormat;
        if (nrComponents == 1)
        {
            internalFormat = dataFormat = GL_RED;
        }
        else if (nrComponents == 3)
        {
            internalFormat = gammaCorrection ? GL_SRGB : GL_RGB;
            dataFormat = GL_RGB;
        }
        else if (nrComponents == 4)
        {
            internalFormat = gammaCorrection ? GL_SRGB_ALPHA : GL_RGBA;
            dataFormat = GL_RGBA;
        }

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); 
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}