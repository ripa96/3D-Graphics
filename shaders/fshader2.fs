#version 330 core

out vec4 FragColor;
  
in vec2 TexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float mixer;

void main(){
    vec4 basea = texture(texture1, TexCoord);
    vec4 overlay = texture(texture2, TexCoord);
    
    float alpha = overlay.a * mixer;

    FragColor = vec4(
        mix(basea.rgb, overlay.rgb, alpha),
        1.0
    );
}    