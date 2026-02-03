#version 330 core

in vec3 ourColor;
out vec4 FragColor;

void main() {
    //FragColor = vec4(0.2, 0.3, 0.4, 1.0); // Dark blue-gray (hospital vibe)
    FragColor = vec4(ourColor, 1.0);
}