#version 410

/* Parámetros uniform */
uniform vec3 Ka;
uniform vec3 Kd;
uniform vec3 Ks;
uniform float expEspecular;

uniform vec3 Ia;
uniform vec3 Id;
uniform vec3 Is;
uniform vec3 posLuz;
uniform vec3 dirLuz;
uniform float gamma;

uniform sampler2D muestreador;   // Sampler para comunicar con la unidad de textura

/* Parámetros de entrada */
in salidaVS
{
    vec3 normal;
    vec3 position;
    vec2 cTextura;
} entrada;

/* Parámetros de salida */
out vec4 colorFragmento;

/* Definición de la constante pi */
#define M_PI 3.1415926535897932384626433832795


/* Subrutinas */
subroutine vec3 fCalcularColor();
subroutine uniform fCalcularColor uMetodoColorElegido;

subroutine (fCalcularColor)
vec3 usarLuzAmbientalSinTextura ()
{
    vec3 ambiente = (Ia * Ka);
    return ambiente;
}

subroutine (fCalcularColor)
vec3 usarLuzAmbientalConTextura ()
{
    vec3 ambiente = (Ia * texture(muestreador, entrada.cTextura).rgb);
    return ambiente;
}

subroutine ( fCalcularColor )
vec3 usarLuzPuntualSinTextura ()
{
    vec3 n = normalize(entrada.normal);

    vec3 l = normalize(posLuz-entrada.position);
    vec3 v = normalize(-entrada.position);
    vec3 r = reflect(-l, n);

    vec3 diffuse = (Id * Kd * max( dot(l,n), 0.0));
    vec3 specular;

    specular = (Is * Ks * pow( max( dot(r,v), 0.0), expEspecular));

    return diffuse + specular;
}


subroutine ( fCalcularColor )
vec3 usarLuzPuntualConTextura ()
{
    vec3 colorBase = texture ( muestreador, entrada.cTextura ).rgb;
    vec3 n = normalize(entrada.normal);

    vec3 l = normalize(posLuz-entrada.position);
    vec3 v = normalize(-entrada.position);
    vec3 r = reflect(-l, n);

    vec3 diffuse = (Id * colorBase * max( dot(l,n), 0.0));
    vec3 specular;

    specular = (Is * Ks * pow( max( dot(r,v), 0.0), expEspecular));

    return diffuse + specular;
}


subroutine ( fCalcularColor )
vec3 usarLuzDireccionalSinTextura ()
{
    vec3 n = normalize(entrada.normal);

    vec3 l = -dirLuz;
    vec3 v = normalize(-entrada.position);
    vec3 r = reflect(-l, n);

    vec3 diffuse = (Id * Kd * max( dot(l,n), 0.0));
    vec3 specular;

    specular = (Is * Ks * pow( max( dot(r,v), 0.0), expEspecular));

    return diffuse + specular;
}

subroutine ( fCalcularColor )
vec3 usarLuzDireccionalConTextura ()
{
    vec3 colorBase = texture ( muestreador, entrada.cTextura ).rgb;
    vec3 n = normalize(entrada.normal);

    vec3 l = -dirLuz;
    vec3 v = normalize(-entrada.position);
    vec3 r = reflect(-l, n);

    vec3 diffuse = (Id * colorBase * max( dot(l,n), 0.0));
    vec3 specular;

    specular = (Is * Ks * pow( max( dot(r,v), 0.0), expEspecular));

    return diffuse + specular;
}

subroutine ( fCalcularColor )
vec3 usarLuzFocalSinTextura ()
{
    vec3 l = normalize(posLuz-entrada.position);
    vec3 d = dirLuz;
    float cosGamma = cos(gamma * M_PI / 180.0);
    float spotFactor = 1.0;

    if (dot(-l,d) < cosGamma) {spotFactor = 0.0;}

    vec3 n = normalize(entrada.normal);
    vec3 v = normalize(-entrada.position);
    vec3 r = reflect(-l, n );

    vec3 diffuse = (Id * Kd * max(dot(l,n), 0.0));
    vec3 specular = (Is * Ks * pow( max( dot(r,v), 0.0), expEspecular));

    return spotFactor * (diffuse + specular);
}

subroutine ( fCalcularColor )
vec3 usarLuzFocalConTextura ()
{
    vec3 colorBase = texture ( muestreador, entrada.cTextura ).rgb;
    vec3 l = normalize(posLuz-entrada.position);
    vec3 d = dirLuz;
    float cosGamma = cos(gamma * M_PI / 180.0);
    float spotFactor = 1.0;

    if (dot(-l,d) < cosGamma) {spotFactor = 0.0;}

    vec3 n = normalize(entrada.normal);
    vec3 v = normalize(-entrada.position);
    vec3 r = reflect(-l, n );

    vec3 diffuse = (Id * colorBase * max(dot(l,n), 0.0));
    vec3 specular = (Is * Ks * pow( max( dot(r,v), 0.0), expEspecular));

    return spotFactor * (diffuse + specular);
}

void main () {
    colorFragmento = vec4(uMetodoColorElegido(), 1.0);
};