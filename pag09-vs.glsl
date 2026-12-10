#version 410

layout (location = 0) in vec3 vPosicion;
layout (location = 1) in vec3 vNormal;
layout (location = 2) in vec2 cTextura;

uniform mat4 matrizModeladoVision; /* Para aplicar a los vectores normales y tangentes */
uniform mat4 matrizModeladoVisionProyeccion; /* Para aplicar a los vértices */

out salidaVS
{
    vec3 normal;
    vec3 position;
    vec2 cTextura;
}
salida;

void main () {

    salida.normal = vec3( matrizModeladoVision * vec4(vNormal, 0.0) );
    salida.position = vec3( matrizModeladoVision * vec4(vPosicion, 1.0) );
    salida.cTextura = cTextura;

    gl_Position = matrizModeladoVisionProyeccion * vec4 ( vPosicion, 1 );
}