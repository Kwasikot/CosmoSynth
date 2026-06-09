attribute highp vec2 posAttr;
uniform highp mat4 matrix;
void main()
{
    gl_Position = matrix * vec4(posAttr, 0.0, 1.0);
}
