#version 120

varying vec4 col;
uniform int pipe;
uniform sampler2D texture;
uniform sampler2D vel_texture;
varying vec2 v_texcoord;
varying vec2 v_velocitiesAttr;

void main()
{
    if (pipe == 0) {
        gl_FragColor = col;
        return;
    }

    vec4 vel_col = texture2D(vel_texture, v_texcoord);

    vec2 motionVector = vec2(0.0, 0.0);
    if (pipe == 2) {
        if (vel_col.g < 0.001)
            motionVector.x = -vel_col.r;
        else
            motionVector.x = vel_col.r;
        if (vel_col.a < 0.001)
            motionVector.y = -vel_col.b;
        else
            motionVector.y = vel_col.b;
    }

    motionVector *= 0.0005;

    float blurRadius = 30.0;
    int numSamples = 1 + int(blurRadius) * 2;
    vec4 color = vec4(0.0);

    for (int i = -int(blurRadius); i <= int(blurRadius); i++) {
        color += texture2D(texture, v_texcoord + motionVector * float(i)) / float(numSamples);
    }

    if (pipe == 1) {
        color.g = v_velocitiesAttr.x > 0.0 ? 1.0 : 0.0;
        color.r = abs(v_velocitiesAttr.x);
        color.a = v_velocitiesAttr.y > 0.0 ? 1.0 : 0.0;
        color.b = abs(v_velocitiesAttr.y);
        gl_FragColor = color;
        return;
    }

    if (pipe == 2) {
        gl_FragColor = color;
        return;
    }

    gl_FragColor = col;
}
