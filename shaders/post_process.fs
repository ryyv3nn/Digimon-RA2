#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec2 uResolution;
uniform int uMode;       // 0=none, 1=sharp_bilinear, 2=fxaa_lite, 3=crt
uniform float uSharpness;
uniform float uVibrance;

out vec4 finalColor;

vec3 applyVibrance(vec3 color, float amount) {
    float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));
    float maxC = max(color.r, max(color.g, color.b));
    float minC = min(color.r, min(color.g, color.b));
    float sat = maxC - minC;
    float boost = (amount - 1.0) * (1.0 - sat);
    return clamp(mix(vec3(luma), color, 1.0 + boost), 0.0, 1.0);
}

vec3 sampleSharp(vec2 uv, vec2 texel, float strength) {
    vec3 c = texture(texture0, uv).rgb;
    vec3 n = texture(texture0, uv + vec2(0.0, -texel.y)).rgb;
    vec3 s = texture(texture0, uv + vec2(0.0,  texel.y)).rgb;
    vec3 e = texture(texture0, uv + vec2( texel.x, 0.0)).rgb;
    vec3 w = texture(texture0, uv + vec2(-texel.x, 0.0)).rgb;
    vec3 blur = (n + s + e + w) * 0.25;
    return clamp(c + (c - blur) * (strength * 1.5), 0.0, 1.0);
}

vec3 sampleFxaaLite(vec2 uv, vec2 texel) {
    vec3 rgbNW = texture(texture0, uv + vec2(-texel.x, -texel.y)).rgb;
    vec3 rgbNE = texture(texture0, uv + vec2( texel.x, -texel.y)).rgb;
    vec3 rgbSW = texture(texture0, uv + vec2(-texel.x,  texel.y)).rgb;
    vec3 rgbSE = texture(texture0, uv + vec2( texel.x,  texel.y)).rgb;
    vec3 rgbM  = texture(texture0, uv).rgb;

    const vec3 lumaW = vec3(0.299, 0.587, 0.114);
    float lumaNW = dot(rgbNW, lumaW);
    float lumaNE = dot(rgbNE, lumaW);
    float lumaSW = dot(rgbSW, lumaW);
    float lumaSE = dot(rgbSE, lumaW);
    float lumaM  = dot(rgbM,  lumaW);

    float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
    float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));

    vec2 dir;
    dir.x = -((lumaNW + lumaNE) - (lumaSW + lumaSE));
    dir.y =  ((lumaNW + lumaSW) - (lumaNE + lumaSE));

    float dirReduce = max((lumaNW + lumaNE + lumaSW + lumaSE) * 0.03125, 0.0078125);
    float rcpDirMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + dirReduce);
    dir = clamp(dir * rcpDirMin, vec2(-4.0), vec2(4.0)) * texel;

    vec3 rgbA = 0.5 * (
        texture(texture0, uv + dir * (1.0 / 3.0 - 0.5)).rgb +
        texture(texture0, uv + dir * (2.0 / 3.0 - 0.5)).rgb);
    vec3 rgbB = rgbA * 0.5 + 0.25 * (
        texture(texture0, uv + dir * -0.5).rgb +
        texture(texture0, uv + dir *  0.5).rgb);

    float lumaB = dot(rgbB, lumaW);
    return (lumaB < lumaMin || lumaB > lumaMax) ? rgbA : rgbB;
}

void main() {
    vec2 res = max(uResolution, vec2(1.0));
    vec2 texel = 1.0 / res;
    vec4 base = texture(texture0, fragTexCoord);
    vec3 rgb = base.rgb;

    if (uMode == 1) {
        rgb = sampleSharp(fragTexCoord, texel, uSharpness);
    } else if (uMode == 2) {
        rgb = mix(sampleFxaaLite(fragTexCoord, texel), sampleSharp(fragTexCoord, texel, uSharpness * 0.5), 0.25);
    } else if (uMode == 3) {
        float scan = 0.90 + 0.10 * sin(fragTexCoord.y * res.y * 3.14159265);
        rgb = sampleSharp(fragTexCoord, texel, 0.25) * scan;
    }

    rgb = applyVibrance(rgb, uVibrance);
    finalColor = vec4(rgb, base.a) * colDiffuse * fragColor;
}
