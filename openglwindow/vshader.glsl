#version 120

attribute vec2 posAttr;
attribute vec3 colAttr;
attribute vec2 a_texcoord;
attribute vec2 velocitiesAttr;

uniform mat4 matrix;

varying vec4 col;
varying vec2 v_texcoord;
varying vec2 v_velocitiesAttr;

void main()
{
    col = vec4(colAttr, 1.0);
    v_texcoord = a_texcoord;
    v_velocitiesAttr = velocitiesAttr;
    gl_Position = matrix * vec4(posAttr, 0.0, 1.0);
}
