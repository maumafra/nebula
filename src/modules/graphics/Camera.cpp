#include "Camera.h"

namespace nebula {
    namespace graphics {

Camera::Camera(int width,
    int height,
    float nearClip,
    float farClip)
    : width((float)width)
    , height((float)height)
    , nearClip(nearClip)
    , farClip(farClip) 
    , projectionMatrix(glm::ortho(0.0f, (float)width, (float)height, 0.0f, nearClip, farClip))
    , viewMatrix(glm::mat4(1.0f))
    {}

void Camera::moveCamera(float x, float y) {
    this->position.x -= x;
    this->position.y -= y;
    recalculateView();
}

void Camera::moveCameraTo(float x, float y) {
    this->position.x = -x;
    this->position.y = -y;
    recalculateView();
}

void Camera::pointCameraTo(float x, float y) {
    float pointX = width/2 - x;
    float pointY = height/2 - y;
    this->position.x = pointX;
    this->position.y = pointY;
    recalculateView();
}

void Camera::set(int width, int height, float nearClip, float farClip) {
    this->width = (float)width;
    this->height = (float)height;
    this->nearClip = nearClip;
    this->farClip = farClip;
    recalculateProjection();
}

void Camera::setSize(int width, int height) {
    this->width = (float)width;
    this->height = (float)height;
    recalculateProjection();
}

void Camera::setClip(float nearClip, float farClip) {
    this->nearClip = nearClip;
    this->farClip = farClip;
    recalculateProjection();
}

float Camera::getNearClip() {
    return this->nearClip;
}

float Camera::getFarClip() {
    return this->farClip;
}

glm::vec2 Camera::getPosition() {
    return this->position;
}

glm::vec2 Camera::getSize() {
    return glm::vec2(width, height);
}

glm::mat4 Camera::getProjection() {
    return this->projectionMatrix;
}

glm::mat4 Camera::getView() {
    return this->viewMatrix;
}

void Camera::recalculateView() {
    this->viewMatrix = glm::translate(
        glm::mat4(1.0f),
        glm::vec3(
            this->position.x,
            this->position.y,
            0.0f
        )
    );
}

void Camera::recalculateProjection() {
    float visibleWidth = width / zoom;
    float visibleHeight = height / zoom;
    this->projectionMatrix = glm::ortho(0.0f, visibleWidth, visibleHeight, 0.0f, nearClip, farClip);
}

} // graphics
} // nebula