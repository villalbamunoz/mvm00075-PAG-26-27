// TODO Documentar sesión 9 en el README.md
// TODO Añadir UML actualizado según cambios de la sesión 9


#include <iostream>
#include "Renderer.h"
#include "GUI.h"

#include <bits/stdc++.h> // Necesario para generar enteros aleatorios
#include "enumerados.h"


// IMPORTANTE: El include de GLAD debe estar siempre ANTES de el de GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Camara.h"

// --- VARIABLES GLOBALES ---
PAG::MovimientoCamara movimiento_camara = PAG::sinMovCamara; // Este será el movimiento predeterminado
PAG::TransformacionModelado transformacion_modelado = PAG::escalar; // Transformación predeterminada
bool sentido_transformacion_modelado = true; // Sentido de transformación de modelado predeterminado
std::string ruta_obj_seleccionado = PAG::Renderer::getInstancia().getRutaPrimerModelo(); // Colocamos uno de los objetos añadidos de forma predeterminada
std::string shaders_seleccionados = PAG::Renderer::getInstancia().getRutaShadersPredeterminados(); // Shaders que se usarán al cargar modelo
bool boton_izq_raton_pulsado = false;
double pos_x_raton_ultima_pulsacion_tecla_izq = 0;
double pos_y_raton_ultima_pulsacion_tecla_izq = 0;
PAG::TipoLuz tipo_luz_para_anadir = PAG::Puntual;
PAG::PropiedadesLuz propiedades_luz_para_insertar;
PAG::PropiedadesLuz propiedades_luz_seleccionada;
int indice_luz_seleccionada = 0;
std::string ruta_textura_para_cargar;
bool hayCargaTextura = false;

void error_callback ( int errno, const char* desc )
{ std::string aux (desc);
    PAG::GUI::getInstancia().anadir_mensaje("Error de GLFW número ");
    PAG::GUI::getInstancia().anadir_mensaje((const char*)(errno));
    PAG::GUI::getInstancia().anadir_mensaje(": ");
    PAG::GUI::getInstancia().anadir_mensaje(aux);
    PAG::GUI::getInstancia().anadir_mensaje("\n");
}

// - Esta función callback será llamada cada vez que el área de dibujo
// OpenGL deba ser redibujada.
void window_refresh_callback ( GLFWwindow *window ) {
    PAG::Renderer::getInstancia().refrescar_escena(
        PAG::Camara::getInstancia().get_punto_pos_camara(),
        PAG::Camara::getInstancia().get_punto_la(),
        PAG::Camara::getInstancia().get_vector_v(),
        PAG::Camara::getInstancia().get_fov_y_grados(),
        PAG::Camara::getInstancia().get_aspect_ratio(),
        PAG::Camara::getInstancia().get_dist_plano_near(),
        PAG::Camara::getInstancia().get_dist_plano_far()
        );
    // - GLFW usa un doble buffer para que no haya parpadeo. Esta orden
    // intercambia el buffer back (que se ha estado dibujando) por el
    // que se mostraba hasta ahora front. Debe ser la última orden de
    // este callback
    glfwSwapBuffers ( window );
    }

// - Esta función callback será llamada cada vez que se cambie el tamaño
// del área de dibujo OpenGL.
void framebuffer_size_callback ( GLFWwindow *window, int width, int height ) {
    PAG::Renderer::getInstancia().callback_resize(width, height);

    PAG::Renderer::getInstancia().refrescar_escena(
        PAG::Camara::getInstancia().get_punto_pos_camara(),
        PAG::Camara::getInstancia().get_punto_la(),
        PAG::Camara::getInstancia().get_vector_v(),
        PAG::Camara::getInstancia().get_fov_y_grados(),
        PAG::Camara::getInstancia().get_aspect_ratio(),
        PAG::Camara::getInstancia().get_dist_plano_near(),
        PAG::Camara::getInstancia().get_dist_plano_far()
        );
}

// - Esta función callback será llamada cada vez que se pulse una tecla
// dirigida al área de dibujo OpenGL.
void key_callback ( GLFWwindow *window, int key, int scancode, int action, int mods ){
    if ( key == GLFW_KEY_ESCAPE && action == GLFW_PRESS ) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    // Recibimos los controles de teclado según el movimiento de cámara
    switch (movimiento_camara) {
        case PAG::Pan:
            if ( key == GLFW_KEY_A ) {
                PAG::Camara::getInstancia().pan(true);
            }
            if ( key == GLFW_KEY_D ) {
                PAG::Camara::getInstancia().pan(false);
            }
            break;

        case PAG::Tilt:
            if ( key == GLFW_KEY_W ) {
                PAG::Camara::getInstancia().tilt(true);
            }
            if ( key == GLFW_KEY_S ) {
                PAG::Camara::getInstancia().tilt(false);
            }

            break;

        case PAG::Dolly:
            if ( key == GLFW_KEY_W ) {
                PAG::Camara::getInstancia().dolly(PAG::xPos);
            }
            if ( key == GLFW_KEY_S ) {
                PAG::Camara::getInstancia().dolly(PAG::xNeg);
            }
            if ( key == GLFW_KEY_A ) {
                PAG::Camara::getInstancia().dolly(PAG::zPos);
            }
            if ( key == GLFW_KEY_D ) {
                PAG::Camara::getInstancia().dolly(PAG::zNeg);
            }
            break;

        case PAG::Crane:
            if ( key == GLFW_KEY_W ) {
                PAG::Camara::getInstancia().crane(true);
            }
            if ( key == GLFW_KEY_S ) {
                PAG::Camara::getInstancia().crane(false);
            }
            break;

        case PAG::Orbit:
            if ( key == GLFW_KEY_W ) {
                PAG::Camara::getInstancia().orbit(PAG::latNeg);
            }
            if ( key == GLFW_KEY_S ) {
                PAG::Camara::getInstancia().orbit(PAG::latPos);
            }
            if ( key == GLFW_KEY_A ) {
                PAG::Camara::getInstancia().orbit(PAG::lonNeg);
            }
            if ( key == GLFW_KEY_D ) {
                PAG::Camara::getInstancia().orbit(PAG::lonPos);
            }
            break;

        case PAG::Zoom:
            if ( key == GLFW_KEY_W ) {
                PAG::Camara::getInstancia().zoom(true);
            }
            if ( key == GLFW_KEY_S ) {
                PAG::Camara::getInstancia().zoom(false);
            }
            break;

    }

    // Aquí se añadirá la comunicación del evento de tecla con la GUI en caso de que vayamos a usarlo
}


// - Esta función callback será llamada cada vez que se pulse algún botón del ratón sobre el área de dibujo OpenGL.
void mouse_button_callback ( GLFWwindow *window, int button, int action, int mods ) {
    if ( action == GLFW_PRESS ){
        // Comunicamos el evento a la interfaz
        PAG::GUI::getInstancia().evento_boton_raton(button, true);

        // Guardamos la información en las variables globales
        boton_izq_raton_pulsado = true;
        glfwGetCursorPos(window, &pos_x_raton_ultima_pulsacion_tecla_izq, &pos_y_raton_ultima_pulsacion_tecla_izq);
    }
    else if ( action == GLFW_RELEASE )
    {

        // Comunicamos el evento a la interfaz
        PAG::GUI::getInstancia().evento_boton_raton(button, false);

        // Guardamos la información en la variable global
        boton_izq_raton_pulsado = false;
    }
}

// - Esta función callback será llamada cada vez que se mueva el ratón
static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {

    // Comunicamos el evento a la GUI
    PAG::GUI::getInstancia().evento_movimiento_raton(xpos, ypos);

    if (boton_izq_raton_pulsado) {
        double diferencia_x = pos_x_raton_ultima_pulsacion_tecla_izq - xpos;
        double diferencia_y = pos_y_raton_ultima_pulsacion_tecla_izq - ypos;

        // Actuamos según el movimiento seleccionado
        switch (movimiento_camara) {
        case PAG::Pan:
            if ( diferencia_x > 0 ) {
                PAG::Camara::getInstancia().pan(true);
            } else {
                PAG::Camara::getInstancia().pan(false);
            }
            break;

        case PAG::Tilt:
            if ( diferencia_y > 0 ) {
                PAG::Camara::getInstancia().tilt(true);
            } else {
                PAG::Camara::getInstancia().tilt(false);
            }

            break;

        case PAG::Dolly:
            if ( diferencia_x > 0 )  {
                PAG::Camara::getInstancia().dolly(PAG::xPos);
            } else {
                PAG::Camara::getInstancia().dolly(PAG::xNeg);
            }

            if ( diferencia_y > 0 )  {
                PAG::Camara::getInstancia().dolly(PAG::zPos);
            } else {
                PAG::Camara::getInstancia().dolly(PAG::zNeg);
            }
            break;

        case PAG::Crane:
            if ( diferencia_y > 0 ){
                PAG::Camara::getInstancia().crane(true);
            } else {
                PAG::Camara::getInstancia().crane(false);
            }
            break;

        case PAG::Orbit:
            if ( diferencia_x > 0 ){
                PAG::Camara::getInstancia().orbit(PAG::latNeg);
            } else {
                PAG::Camara::getInstancia().orbit(PAG::latPos);
            }

            if ( diferencia_y > 0 ) {
                PAG::Camara::getInstancia().orbit(PAG::lonNeg);
            } else {
                PAG::Camara::getInstancia().orbit(PAG::lonPos);
            }
            break;

        case PAG::Zoom:
            if ( diferencia_y > 0 ) {
                PAG::Camara::getInstancia().zoom(true);
            } else {
                PAG::Camara::getInstancia().zoom(false);
            }
            break;
        case PAG::sinMovCamara:
            break;
        }




    }
}

// - Esta función callback será llamada cada vez que se mueva la rueda
// del ratón sobre el área de dibujo OpenGL.
void scroll_callback( GLFWwindow *window, double xoffset, double yoffset )
{

    /*
 *
 * Elegimos 3 valores aleatorios entre 0 y 1 para los 3 parámetros que definen el color de fondo. Para ello:
 * rand() devuelve un entero aleatorio entre 0 y RAND_MAX. El valor de RAND_MAX depende del compilador,
 * pero cualquier número entre 0 y RAND_MAX dividido entre RAND_MAX devuelve un valor entre 0 y 1.
 * Para que el resultado sea entero, convertimos dividendo y divisor previamente a flotantes con un cast.
 * Repetimos esta operación 3 veces, una para cada parámetro RGB. Dejamos la transparencia siempre a 1 (opaco)
 * Así, cada vez que se mueva la rueda del ratón, el fondo cambia a un color aleatorio.
 */
    PAG::Renderer::getInstancia().set_color_borrado_frame_buffer( (float)(rand()) / (float)(RAND_MAX),
        (float)(rand()) / (float)(RAND_MAX),
        (float)(rand()) / (float)(RAND_MAX),
        1.0 );

    // Llamamos aquí al callback de refrescar ventana, pues acabamos de provocar un cambio.
    window_refresh_callback(window);


}


int main() {

    PAG::GUI::getInstancia().anadir_mensaje("Starting Application PAG - Prueba 01 \n");

    // Semilla para la generación de números aleatorios
    srand(time(0));

    // (GLFWerrorfun) es un cast que GLFW necesita
    glfwSetErrorCallback ( (GLFWerrorfun) error_callback );


    // - Inicializa GLFW. Es un proceso que sólo debe realizarse una vez en la aplicación
    if ( glfwInit () != GLFW_TRUE ) {
        PAG::GUI::getInstancia().anadir_mensaje("Failed to initialize GLFW \n");

    return -1;
    }
    // - Definimos las características que queremos que tenga el contexto gráfico
    // OpenGL de la ventana que vamos a crear. Por ejemplo, el número de muestras o el
    // modo Core Profile.
    glfwWindowHint ( GLFW_SAMPLES, 4 ); // - Activa antialiasing con 4 muestras.
    glfwWindowHint ( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE ); // - Esta y las 2
    glfwWindowHint ( GLFW_CONTEXT_VERSION_MAJOR, 4 ); // siguientes activan un contexto
    glfwWindowHint ( GLFW_CONTEXT_VERSION_MINOR, 3 ); // OpenGL Core Profile 4.3.
    // - Definimos el puntero para guardar la dirección de la ventana de la aplicación y
    // la creamos
    GLFWwindow *window;
    // - Tamaño, título de la ventana, en ventana y no en pantalla completa,
    // sin compartir recursos con otras ventanas.
    window = glfwCreateWindow ( 1024, 576, "PAG Introduction", nullptr, nullptr );
    // - Comprobamos si la creación de la ventana ha tenido éxito.
    if ( window == nullptr )
    {
        PAG::GUI::getInstancia().anadir_mensaje("Failed to open GLFW window \n");
    glfwTerminate (); // - Liberamos los recursos que ocupaba GLFW.
    return -2;
    }
    // - Hace que el contexto OpenGL asociado a la ventana que acabamos de crear pase a
    // ser el contexto actual de OpenGL para las siguientes llamadas a la biblioteca
    glfwMakeContextCurrent ( window );
    // - Ahora inicializamos GLAD.
    if ( !gladLoadGLLoader ( (GLADloadproc) glfwGetProcAddress ) ) {
        PAG::GUI::getInstancia().anadir_mensaje("GLAD initialization failed \n");
        glfwDestroyWindow ( window ); // - Liberamos los recursos que ocupaba GLFW.
        window = nullptr;
        glfwTerminate ();
        return -3;
        }

    PAG::GUI::getInstancia().inicializarGUI_GLFW_OpenGL(window);

    // - Interrogamos a OpenGL para que nos informe de las propiedades del contexto
    // 3D construido.
    PAG::GUI::getInstancia().anadir_mensaje(PAG::Renderer::getInstancia().get_propiedades_del_contexto());
    PAG::GUI::getInstancia().anadir_mensaje("\n");

    // - Registramos los callbacks que responderán a los eventos principales
    glfwSetWindowRefreshCallback ( window, window_refresh_callback );
    glfwSetFramebufferSizeCallback ( window, framebuffer_size_callback );
    glfwSetKeyCallback ( window, key_callback );
    glfwSetMouseButtonCallback ( window, mouse_button_callback );
    glfwSetScrollCallback ( window, scroll_callback );
    glfwSetCursorPosCallback(window, cursor_position_callback);

    // - Le decimos a OpenGL que tenga en cuenta la profundidad a la hora de dibujar.
    // No tiene por qué ejecutarse en cada paso por el ciclo de eventos.
    PAG::Renderer::getInstancia().habilitar_profundidad();



    // Antes del ciclo de eventos cargamos los modelos predeterminados e inicializamos OpenGL
    try {
        PAG::Renderer::getInstancia().anadirLucesPredeterminadas();
        PAG::Renderer::getInstancia().anadirModelosPredeterminados();
        PAG::Renderer::getInstancia().inicializaOpenGL();
    } catch (std::exception &e) {
        PAG::GUI::getInstancia().anadir_mensaje(e.what());
    }


    // - CICLO DE EVENTOS DE LA APLICACIÓN.
    // La condición de parada es que la
    // ventana principal deba cerrarse. Por ejemplo, si el usuario pulsa el
    // botón de cerrar la ventana (la X).
    while ( !glfwWindowShouldClose ( window ) )
    {
        try {

            // - Obtiene y organiza los eventos pendientes, tales como pulsaciones de
            // teclas o de ratón, etc. Siempre al final de cada iteración del ciclo
            // de eventos y después de glfwSwapBuffers(window);
            glfwPollEvents ();

            PAG::Renderer::getInstancia().refrescar_escena(
                PAG::Camara::getInstancia().get_punto_pos_camara(),
                PAG::Camara::getInstancia().get_punto_la(),
                PAG::Camara::getInstancia().get_vector_v(),
                PAG::Camara::getInstancia().get_fov_y_grados(),
                PAG::Camara::getInstancia().get_aspect_ratio(),
                PAG::Camara::getInstancia().get_dist_plano_near(),
                PAG::Camara::getInstancia().get_dist_plano_far()
                );

            PAG::GUI::getInstancia().crear_frame();

            // ---------------------------------------------------------------------------------------------------------

            // --- VENTANA DE MENSAJES ---
            PAG::GUI::getInstancia().dibujar_ventana_mensajes();

            // ---------------------------------------------------------------------------------------------------------

            // --- VENTANA DE SELECCIÓN DE COLOR DE FONDO ---
            float* color_borrado_frame_buffer = PAG::Renderer::getInstancia().get_color_borrado_frame_buffer();
            PAG::GUI::getInstancia().dibujar_ventana_seleccion_color(color_borrado_frame_buffer);
            PAG::Renderer::getInstancia().set_color_borrado_frame_buffer(
                           color_borrado_frame_buffer[0],
                           color_borrado_frame_buffer[1],
                           color_borrado_frame_buffer[2],
                           1);


            // ---------------------------------------------------------------------------------------------------------

            // --- VENTANA DE SELECCIÓN DE MOVIMIENTO DE LA CÁMARA---
            PAG::GUI::getInstancia().dibujar_ventana_movimientos_camara(&movimiento_camara);


            // ---------------------------------------------------------------------------------------------------------

            // --- VENTANA DE SELECCIÓN DE TRANSFORMACIÓN DE MODELADO


            bool hayTransformacion = false;
            bool hayBorradoModelo = false;
            PAG::GUI::getInstancia().dibujar_ventana_transformacion_y_borrado(
                PAG::Renderer::getInstancia().getRutasModelos(),
                &hayTransformacion,
                &hayBorradoModelo,
                &transformacion_modelado,
                &sentido_transformacion_modelado,
                &ruta_obj_seleccionado
            );
            if (hayTransformacion) {
                PAG::Renderer::getInstancia().aplicarTransformacion(ruta_obj_seleccionado,
                    transformacion_modelado, sentido_transformacion_modelado);
                hayTransformacion = false; // Volvemos a colocar a false, para no aplicar la misma transformación en bucle
            }
            if (hayBorradoModelo) {
                PAG::Renderer::getInstancia().borrarModelo(ruta_obj_seleccionado);

                // Recuperamos el valor inicial
                hayBorradoModelo = false;

                // Dejamos como seleccionado el primer modelo de la lista, si lo hay
                std::vector<std::string> rutas = PAG::Renderer::getInstancia().getRutasModelos();
                if (rutas.empty()) {
                    ruta_obj_seleccionado = "";
                } else {
                    ruta_obj_seleccionado = rutas[0];
                }
            }
            // ---------------------------------------------------------------------------------------------------------

            // --- VENTANA DE CARGA DE NUEVOS MODELOS ---
            std::string rutaNuevoModelo;
            PAG::GUI::getInstancia().dibujar_ventana_carga_modelos(&rutaNuevoModelo, &shaders_seleccionados);
            if (!rutaNuevoModelo.empty()) {
                // Cargamos el modelo pedido
                PAG::Renderer::getInstancia().anadirModelo(rutaNuevoModelo, shaders_seleccionados);

                // Marcamos el modelo recién introducido como el seleccionado
                ruta_obj_seleccionado = rutaNuevoModelo;

                // Devolvemos las variables a sus valores iniciales tras la carga
                rutaNuevoModelo = "";
            }
            // ---------------------------------------------------------------------------------------------------------
            // -- VENTANA DE SELECCIÓN DE PARÁMETROS DEL MATERIAL --
            bool cambiarModoVisualizacion = false;
            PAG::Modelo* pModeloSeleccionado =
                PAG::Renderer::getInstancia().getReferenciaModelo(ruta_obj_seleccionado);
            if (pModeloSeleccionado == nullptr) {
                // Si no hay un modelo, hacemos la llamada con datos placeholder para que la ventana se dibuje correctamente
                PAG::GUI::getInstancia().dibujar_ventana_material(
                PAG::Renderer::getInstancia().getRutasModelos(),
                &ruta_obj_seleccionado,
                nullptr,
                nullptr,
                nullptr,
                nullptr,
                &cambiarModoVisualizacion,
                &hayCargaTextura,
                &ruta_textura_para_cargar
                );
            }  else {
                // Si sí hay un modelo, hacemos la llamada con sus datos
                PAG::GUI::getInstancia().dibujar_ventana_material(
                PAG::Renderer::getInstancia().getRutasModelos(),
                &ruta_obj_seleccionado,
                pModeloSeleccionado->getReferenciaMaterial()->getPunteroColorAmbiente(),
                pModeloSeleccionado->getReferenciaMaterial()->getPunteroColorDifuso(),
                pModeloSeleccionado->getReferenciaMaterial()->getPunteroColorEspecular(),
                pModeloSeleccionado->getReferenciaMaterial()->getPunteroExpEspecular(),
                &cambiarModoVisualizacion,
                &hayCargaTextura,
                &ruta_textura_para_cargar
                );
            }

            if (cambiarModoVisualizacion) {
                PAG::Renderer::getInstancia().cambiarModoVisualizacion();
                cambiarModoVisualizacion = false;
            }

            if (hayCargaTextura) {
                PAG::Renderer::getInstancia().cargarTexturaEnModelo(ruta_textura_para_cargar, ruta_obj_seleccionado);
                hayCargaTextura = false;
            }


            // ---------------------------------------------------------------------------------------------------------
            // -- VENTANA DE ADICIÓN DE LUCES --
            bool hayAdicionLuz = false;
            // propiedades_luz_seleccionada = PAG::Renderer::getInstancia().getPropiedadesLuz(indice_luz_seleccionada);
            PAG::GUI::getInstancia().dibujar_ventana_anadir_luces(&tipo_luz_para_anadir, &propiedades_luz_para_insertar, &hayAdicionLuz );
            if (hayAdicionLuz) {
                hayAdicionLuz = false;
                switch (tipo_luz_para_anadir) {
                    case PAG::Ambiental:
                        PAG::Renderer::getInstancia().anadirLuzAmbiental(propiedades_luz_para_insertar.ia);
                        break;
                    case PAG::Puntual:
                        PAG::Renderer::getInstancia().anadirLuzPuntual(
                            propiedades_luz_para_insertar.pos,
                            propiedades_luz_para_insertar.id,
                            propiedades_luz_para_insertar.is);
                        break;
                    case PAG::Direccional:
                        PAG::Renderer::getInstancia().anadirLuzDireccional(
                            propiedades_luz_para_insertar.dir,
                            propiedades_luz_para_insertar.id,
                            propiedades_luz_para_insertar.is);
                        break;
                    case PAG::Focal:
                        PAG::Renderer::getInstancia().anadirLuzFocal(
                            propiedades_luz_para_insertar.pos,
                            propiedades_luz_para_insertar.dir,
                            propiedades_luz_para_insertar.gamma,
                            propiedades_luz_para_insertar.id,
                            propiedades_luz_para_insertar.is);
                        break;
                    default:
                        break;
                }
            }


            // ---------------------------------------------------------------------------------------------------------
            // -- VENTANA DE GESTIÓN DE LUCES --

            bool hayBorradoGlobalLuces = false;
            bool hayBorradoParticularLuces = false;

            propiedades_luz_seleccionada = PAG::Renderer::getInstancia().getPropiedadesLuz(indice_luz_seleccionada);

            PAG::PropiedadesLuz propiedades_anteriores = propiedades_luz_seleccionada;
            int indiceLuzAnterior = indice_luz_seleccionada;
            PAG::GUI::getInstancia().dibujar_ventana_gestion_luces(
                &hayBorradoGlobalLuces,
                PAG::Renderer::getInstancia().getNombresLuces(),
                &indice_luz_seleccionada,
                &hayBorradoParticularLuces,
                &propiedades_luz_seleccionada,
                PAG::Renderer::getInstancia().getTipoLuz(indice_luz_seleccionada)
                );

            if (indiceLuzAnterior == indice_luz_seleccionada) {
                PAG::Renderer::getInstancia().setPropiedadesLuz(indice_luz_seleccionada, propiedades_luz_seleccionada);
            }



            // Actualizamos los cambios provocados por la ventana
            if (hayBorradoGlobalLuces) {
                PAG::Renderer::getInstancia().borrarTodasLasLuces();
                hayBorradoGlobalLuces = false;
                indice_luz_seleccionada = -1;
            }

            if (hayBorradoParticularLuces) {
                PAG::Renderer::getInstancia().borrarLuz(indice_luz_seleccionada);
                hayBorradoParticularLuces = false;
                indice_luz_seleccionada = -1;
            }

        } catch (std::exception &e) {
            PAG::GUI::getInstancia().anadir_mensaje(e.what());
        }

        // Último paso de renderización del frame
        PAG::GUI::getInstancia().renderizar_frame();
        glfwSwapBuffers(window);



    }

    // - Una vez terminado el ciclo de eventos, liberar recursos, etc.
    PAG::GUI::getInstancia().anadir_mensaje("Finishing application pag prueba \n");

    PAG::GUI::getInstancia().liberar_recursos_gui();
    glfwDestroyWindow ( window ); // - Cerramos y destruimos la ventana de la aplicación.
    window = nullptr;
    glfwTerminate (); // - Liberamos los recursos que ocupaba GLFW.

}