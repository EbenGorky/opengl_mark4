
enum CameraType {
    FREECAM
};

class Camera {
    
    GLFWwindow* window;
    glm::mat4 proj;
    glm::vec3 pos,orientation;
    int width, height;
    float unit;
    float a = 0.0,b = 0.0,g = 0.0;
    Input* input;

public:
    
    Camera(GLFWwindow* window,Input* input);
    ~Camera();

    void FreeCam();

    glm::mat4 get_cam_matrix(CameraType type);

};