#include "GUI.h"

#include <iostream>
#include <ostream>
#include <imgui_stdlib.h>
#include <glm/glm.hpp>

namespace PAG {
    // Inicialización perezosa del singleton (la colocamos al principio por convención).
    GUI* GUI::instancia = nullptr;
    
    
    /**
    * Constructor por defecto
    */
    GUI::GUI() {
        // Inicialización de ImGUI (solo se hace una vez)
        IMGUI_CHECKVERSION();
        ImGui::CreateContext ();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;


    }

    /**
    * Destructor
    */
    GUI::~GUI() {}

    /**
     * Función para liberar los recursos de ImGUI en el momento que deseemos.
     */
    void GUI::liberar_recursos_gui() {

        // Liberamos recursos de ImGUI
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext ();
    }

    /**
    * Consulta del objeto único de la clase
    * @return La dirección de memoria del objeto
    */
    GUI& GUI::getInstancia() {
        // Lazy initialization: si aún no existe, lo crea
        if ( !instancia ) {
            instancia = new GUI();
        }
        return *instancia;
    }

    /**
     * Inicializa los nexos entre ImGUI para GLFW y OpenGL
     * @param ventana Ventana actual de GLFW
     */
    void GUI::inicializarGUI_GLFW_OpenGL(GLFWwindow *ventana) {
        // Inicialización de ImGUI para GLFW y OpenGL
        ImGui_ImplGlfw_InitForOpenGL ( ventana, true );
        ImGui_ImplOpenGL3_Init ();
    }

    /**
     * Crea un frame de ImGUI. Debe ir al principio de la parte de interfaz del ciclo de eventos
     */
    void GUI::crear_frame() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    /**
     * Renderiza un frame de ImGUI. Debe ir al final de la parte de interfaz del ciclo de eventos
     *
     */
    void GUI::renderizar_frame() {
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData ( ImGui::GetDrawData() );
    }

    /**
     * Dibuja la ventana de mensajes que sustituye a la salida estándar
     *
     */
    void GUI::dibujar_ventana_mensajes() {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (10, 10), ImGuiCond_Once );


        if ( ImGui::Begin("Mensajes")){
            ImGui::SetWindowSize(ImVec2 (300, 300));

            // La ventana está desplegada
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // Pintamos los controles
            ImGui::Text(mensajes.c_str());
        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();
    }

    /**
     * Dibuja la ventana que contiene el widget de selección de color y asigna su input al color de
     * borrado de frame buffer
     *
     */
    void GUI::dibujar_ventana_seleccion_color(float* color) {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (10, 450), ImGuiCond_Once );


        if ( ImGui::Begin("Color")){
            ImGui::SetWindowSize(ImVec2 (300, 80));

            // La ventana está desplegada
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // Pintamos los controles
            ImGui::ColorEdit3("Color ventana", color);

        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();
    }


    /**
     * Dibuja la ventana para seleccionar el movimiento actual de la cámara.
     * @param movimiento_seleccionado: Opción del enumerado MovimientoCamara que indica cuál es el movimiento
     * elegido actualmente, para pintar sus instrucciones en la ventana.
     */
    void GUI::dibujar_ventana_movimientos_camara(MovimientoCamara* movimiento_seleccionado) {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (700, 10), ImGuiCond_Once );


        if ( ImGui::Begin("Movimientos de cámara")){
            ImGui::SetWindowSize(ImVec2 (300, 100));

            // La ventana está desplegada
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            bool _changedM;
            int indice_seleccionado;
            // "Traducimos" de enum a entero según el orden en el que los movimientos aparecen en el selector
            switch (*movimiento_seleccionado) {
                case sinMovCamara:
                    indice_seleccionado = 0;
                    break;
                case Pan:
                    indice_seleccionado = 1;
                    break;
                case Tilt:
                    indice_seleccionado = 2;
                    break;
                case Dolly:
                    indice_seleccionado = 3;
                    break;
                case Crane:
                    indice_seleccionado = 4;
                    break;
                case Orbit:
                    indice_seleccionado = 5;
                    break;
                case Zoom:
                    indice_seleccionado = 6;
                    break;
                default:
                    indice_seleccionado = 0;
                    break;

            }

            // Pintamos el selector de movimiento
            if ( _changedM = ImGui::Combo ( "##Movimiento", (int*)&indice_seleccionado,
                "Ninguno\0Pan\0Tilt\0Dolly\0Crane\0Orbit\0Zoom\0\0" ) ) {
            }

            // Pintamos las instrucciones y marcamos el movimiento en el puntero
            switch (indice_seleccionado) {
                case 1:
                    // Pan
                    ImGui::Text("Pan: teclas A y D");
                    *movimiento_seleccionado = Pan;
                    break;
                case 2:
                    // Tilt
                    ImGui::Text("Tilt: teclas W y S");
                    *movimiento_seleccionado = Tilt;
                    break;
                case 3:
                    // Dolly
                    ImGui::Text("Dolly: teclas W, A, S y D");
                    *movimiento_seleccionado = Dolly;
                    break;
                case 4:
                    // Crane
                    ImGui::Text("Crane: teclas W y S");
                    *movimiento_seleccionado = Crane;
                    break;
                case 5:
                    // Orbit
                    ImGui::Text("Orbit: teclas W, A, S y D");
                    *movimiento_seleccionado = Orbit;
                    break;

                case 6:
                    // Zoom
                    ImGui::Text("Zoom: teclas W y S");
                    *movimiento_seleccionado = Zoom;
                    break;
                default:
                    ImGui::Text("Aquí aparecerán los controles");
                    *movimiento_seleccionado = sinMovCamara;
                    break;
            }

        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();


    }

    /**
     * Dibuja la ventana GUI de selección de transformaciones de modelado y de borrado de modelos.
     * @param rutasModelos Vector de string con las rutas a los modelos. Las usamos como identificadores
     * @param hayTransformacion Puntero a bool que colocaremos a true si se ha seleccionado aplicar una transformación
     * @param hayBorrado Puntero a bool que colocaremos a true si se ha seleccionado borrar un modelo
     * @param transformacionSeleccionada Opción del enumerado de transformaciones de modelado correspondiente a la transformación seleccionada
     * @param sentido Sentido (positivo-agrandar / negativo-achicar) de la transformación
     * @param rutaModeloSeleccionado string con ruta al modelo al que aplicamos la acción (trasnformación o borrado)
     */
    void GUI::dibujar_ventana_transformacion_y_borrado(std::vector<std::string> rutasModelos, bool* hayTransformacion,
                                                       bool* hayBorrado, TransformacionModelado* transformacionSeleccionada, bool* sentido,
                                                       std::string* rutaModeloSeleccionado) {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (700, 120), ImGuiCond_Once );


        if ( ImGui::Begin("Transformación y borrado")){
            // La ventana está desplegada
            ImGui::SetWindowSize(ImVec2 (300, 100));
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // --- SELECTOR DE MODELO ---
            if (rutasModelos.empty()) {
                // Si no hay modelos para seleccionar, no mostramos opciones
                ImGui::Text("Cargue modelos para acceder a estas opciones");
            } else {
                // Si sí hay modelos, mostramos opciones
                // Variables necesarias para el selector de modelo
                bool changedMRutaModelo;
                int indiceRutaModeloSeleccionado = -1;

                // Si no hay un modelo seleccionado (se acaba de borrar uno), seleccionamos el primero de la lista
                if (rutaModeloSeleccionado->empty()) {
                    *rutaModeloSeleccionado = rutasModelos[0];
                    indiceRutaModeloSeleccionado = 0;
                } else {
                    // Obtenemos el índice del modelo
                    for (int i = 0; i < rutasModelos.size(); ++i) {
                        if (rutasModelos[i] == *rutaModeloSeleccionado) {
                            indiceRutaModeloSeleccionado = i;
                        }
                    }
                }

                // Para tener opciones variables en un combo no nos sirve ImGui::Combo
                if (ImGui::BeginCombo("##Modelo", rutasModelos[indiceRutaModeloSeleccionado].c_str(), 0)) {
                    for (int i = 0; i < rutasModelos.size(); ++i) {
                        const bool isSelected = (indiceRutaModeloSeleccionado == i);
                        if (ImGui::Selectable(rutasModelos[i].c_str(), isSelected)) {
                            indiceRutaModeloSeleccionado = i;
                        }

                        if (isSelected) {
                            ImGui::SetItemDefaultFocus();
                        }
                    }
                    ImGui::EndCombo();
                }

                // Actualizamos el puntero con la selección hecha
                *rutaModeloSeleccionado = rutasModelos[indiceRutaModeloSeleccionado];

                // --- SELECTOR DE TRANSFORMACIÓN ---
                // Variables necesarias para el selector de transformacion
                bool changedMTransformacion;
                int indiceTransformacionSeleccionado;
                // "Traducimos" de enum a entero según el orden en el que las transformaciones aparecen en el selector
                switch (*transformacionSeleccionada) {
                    case escalar:
                        indiceTransformacionSeleccionado = 0;
                        break;
                    case rotarSobreEjeX:
                        indiceTransformacionSeleccionado = 1;
                        break;
                    case rotarSobreEjeY:
                        indiceTransformacionSeleccionado = 2;
                        break;
                    case rotarSobreEjeZ:
                        indiceTransformacionSeleccionado = 3;
                        break;
                    case trasladarEnEjeX:
                        indiceTransformacionSeleccionado = 4;
                        break;
                    case trasladarEnEjeY:
                        indiceTransformacionSeleccionado = 5;
                        break;
                    case trasladarEnEjeZ:
                        indiceTransformacionSeleccionado = 6;
                        break;
                    default:
                        indiceTransformacionSeleccionado = 0;
                        break;

                }

                // Pintamos el selector de transformación
                if ( changedMTransformacion = ImGui::Combo ( "##Transformación", (int*)&indiceTransformacionSeleccionado,
                                                             "escalar\0rotarSobreEjeX\0rotarSobreEjeY\0rotarSobreEjeZ\0trasladarEnEjeX\0trasladarEnEjeY\0trasladarEnEjeZ\0\0" ) ) {
                }

                // Marcamos la transformación en el puntero
                switch (indiceTransformacionSeleccionado) {
                    case 0:
                        *transformacionSeleccionada = escalar;
                        break;
                    case 1:
                        *transformacionSeleccionada = rotarSobreEjeX;
                        break;
                    case 2:
                        *transformacionSeleccionada = rotarSobreEjeY;
                        break;
                    case 3:
                        *transformacionSeleccionada = rotarSobreEjeZ;
                        break;
                    case 4:
                        *transformacionSeleccionada = trasladarEnEjeX;
                        break;
                    case 5:
                        *transformacionSeleccionada = trasladarEnEjeY;
                        break;
                    case 6:
                        *transformacionSeleccionada = trasladarEnEjeZ;
                        break;
                    default:
                        *transformacionSeleccionada = sinTransModelado;
                        break;
                }



                // --- BOTONES PARA APLICAR TRANSFORMACIÓN ---
                // Pintamos los botones
                // Botón para ir en sentido positivo
                int clickedPos = 0;
                if (ImGui::Button("+"))
                    clickedPos++;
                if (clickedPos & 1)
                {
                    // Indicamos que ha habido una transformación
                    *hayTransformacion = true;
                    *sentido = true;

                    // Con estas líneas podríamos incluir feedback visual por pantalla
                    // ImGui::SameLine();
                    // ImGui::Text("Texto feedback");
                }

                // Botón para ir en sentido negativo
                ImGui::SameLine(); // Lo colocamos en la misma línea que el anterior botón
                int clickedNeg = 0;
                if (ImGui::Button("-"))
                    clickedNeg++;
                if (clickedNeg & 1)
                {
                    // Indicamos que ha habido una transformación
                    *hayTransformacion = true;
                    *sentido = false;

                    // Con estas líneas podríamos incluir feedback visual por pantalla
                    // ImGui::SameLine();
                    // ImGui::Text("Texto feedback");
                }

                // --- BOTÓN DE BORRADO ---
                ImGui::SameLine(); // Lo colocamos en la misma línea que el anterior botón
                int clickedBorrado = 0;
                if (ImGui::Button("Borrar"))
                    clickedBorrado++;
                if (clickedBorrado & 1)
                {
                    // Indicamos que ha habido una transformación
                    *hayBorrado = true;

                    // Con estas líneas podríamos incluir feedback visual por pantalla
                    // ImGui::SameLine();
                    // ImGui::Text("Texto feedback");
                }
                }


        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();

    }

    /**
     * Dibuja la ventana GUI para cargar modelos con un shader concreto.
     * @param rutaModelo Puntero a string que contiene la ruta donde se encuentra el modelo seleccionado
     * @param nombreShaders Puntero a string que contiene el nombre de los shaders introducido
     */
    void GUI::dibujar_ventana_carga_modelos(std::string* rutaModelo, std::string* nombreShaders) {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (700, 230), ImGuiCond_Once );


        if ( ImGui::Begin("Carga de modelos")){
            ImGui::SetWindowSize(ImVec2 (300, 100));

            // La ventana está desplegada
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // Pintamos la caja de texto para el nombre de los shaders
            ImGui::Text("Shaders: ");
            ImGui::SameLine();
            ImGui::InputText ( "##", nombreShaders, 1 );

            // Pintamos el botón de selección de modelo
            int clickedPos = 0;
            if (ImGui::Button("Elegir modelo"))
                clickedPos++;
            if (clickedPos & 1)
            {
                dialogoSeleccionArchivos.Open();

                // Con estas líneas podríamos incluir feedback visual por pantalla
                // ImGui::SameLine();
                // ImGui::Text("Modelo cargado");
            }


        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();


        dialogoSeleccionArchivos.SetTitle("Selección de fichero OBJ");
        dialogoSeleccionArchivos.SetTypeFilters({ ".obj" });

        dialogoSeleccionArchivos.Display();

        if(dialogoSeleccionArchivos.HasSelected())
        {
            // Añadimos el modelo a la escena
            *rutaModelo = dialogoSeleccionArchivos.GetSelected().string();

            // Limpiamos la selección
            dialogoSeleccionArchivos.ClearSelected();
        }
    }

    /**
     * Dibuja la ventana de gestión de material
     * @param rutasModelos Vector de strings con las rutas a los modelos cargados actualmente
     * @param rutaModeloSeleccionado Puntero a string en el que introduciremos la ruta al modelo seleccionado por el usuario
     * @param colorAmbiente Puntero al color ambiente del material del modelo seleccionado actualmente
     * @param colorDifuso Puntero al color difuso del material del modelo seleccionado actualmente
     * @param colorEspecular Puntero al color especular del material del modelo seleccionado actualmente
     * @param exponenteEspecular Puntero al exponente especular del material del modelo seleccionado actualmente
     * @param cambiarModoVisualizacion Puntero a booleano que colocaremos a verdadero si el usuario ha elegido cambiar el
     *      modo de visualización. Debe estar a falso en la llamada exterior.
     * @param hayCargaTextura Puntero a booleano cuyo valor pondremos a True si el usuario ha elegido cambiar el modo de visualización
     * @param rutaTexturaParaCargar Puntero a cadena de caracteres en cuyo contenido alojaremos la ruta del fichero PNG
     *      que el usuario ha elegido como textura para cargar.
     */
    void GUI::dibujar_ventana_material(std::vector<std::string> rutasModelos, std::string *rutaModeloSeleccionado,
                                       glm::vec3* colorAmbiente, glm::vec3* colorDifuso, glm::vec3* colorEspecular, glm::float32* exponenteEspecular,
                                       bool* cambiarModoVisualizacion, bool* hayCargaTextura, std::string* rutaTexturaParaCargar) {

        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (700, 335), ImGuiCond_Once );

        if ( ImGui::Begin("Material")){
            // La ventana está desplegada
            ImGui::SetWindowSize(ImVec2 (300, 200));
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // --- SELECTOR DE MODELO ---
            if (rutasModelos.empty()) {
                // Si no hay modelos para seleccionar, no mostramos opciones
                ImGui::Text("Cargue modelos para acceder a estas opciones");
            } else {
                // Si sí hay modelos, mostramos opciones
                // Variables necesarias para el selector de modelo
                bool changedMRutaModelo;
                int indiceRutaModeloSeleccionado = -1;

                // Si no hay un modelo seleccionado, seleccionamos el primero de la lista
                if (rutaModeloSeleccionado->empty()) {
                    *rutaModeloSeleccionado = rutasModelos[0];
                    indiceRutaModeloSeleccionado = 0;
                } else {
                    // Obtenemos el índice del modelo
                    for (int i = 0; i < rutasModelos.size(); ++i) {
                        if (rutasModelos[i] == *rutaModeloSeleccionado) {
                            indiceRutaModeloSeleccionado = i;
                        }
                    }
                }

                // Para tener opciones variables en un combo no nos sirve ImGui::Combo
                if (ImGui::BeginCombo("##Modelo", rutasModelos[indiceRutaModeloSeleccionado].c_str(), 0)) {
                    for (int i = 0; i < rutasModelos.size(); ++i) {
                        const bool isSelected = (indiceRutaModeloSeleccionado == i);
                        if (ImGui::Selectable(rutasModelos[i].c_str(), isSelected)) {
                            indiceRutaModeloSeleccionado = i;
                        }

                        if (isSelected) {
                            ImGui::SetItemDefaultFocus();
                        }
                    }
                    ImGui::EndCombo();
                }

                // Actualizamos el puntero con la selección hecha
                *rutaModeloSeleccionado = rutasModelos[indiceRutaModeloSeleccionado];

                // --- SELECTORES DE MATERIAL --

                // Pintamos los selectores para los 3 colores del material
                float fColorAmbiente[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                    (*colorAmbiente)[0],
                    (*colorAmbiente)[1],
                    (*colorAmbiente)[2]
                };
                ImGui::ColorEdit3("Ambiente", fColorAmbiente);
                (*colorAmbiente)[0] = fColorAmbiente[0];
                (*colorAmbiente)[1] = fColorAmbiente[1];
                (*colorAmbiente)[2] = fColorAmbiente[2];


                float fColorDifuso[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                    (*colorDifuso)[0],
                    (*colorDifuso)[1],
                    (*colorDifuso)[2]
                };
                ImGui::ColorEdit3("Difuso", fColorDifuso);
                (*colorDifuso)[0] = fColorDifuso[0];
                (*colorDifuso)[1] = fColorDifuso[1];
                (*colorDifuso)[2] = fColorDifuso[2];


                float fColorEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                    (*colorEspecular)[0],
                    (*colorEspecular)[1],
                    (*colorEspecular)[2]
                };
                ImGui::ColorEdit3("Especular", fColorEspecular);
                (*colorEspecular)[0] = fColorEspecular[0];
                (*colorEspecular)[1] = fColorEspecular[1];
                (*colorEspecular)[2] = fColorEspecular[2];


                // Pintamos las cajas de texto para introducir el exponente especular
                ImGui::Text("Exponente especular: ");
                ImGui::SameLine();
                ImGui::InputFloat ( "##", exponenteEspecular );


                // --- BOTÓN DE SELECCIÓN DE TEXTURA ---
                int clickedPosTextura = 0;
                if (ImGui::Button("Cargar textura"))
                    clickedPosTextura++;
                if (clickedPosTextura & 1)
                {
                    dialogoSeleccionArchivos.Open();
                    // Con estas líneas podríamos incluir feedback visual por pantalla
                    // ImGui::SameLine();
                    // ImGui::Text("Textura cargada");

                }

                dialogoSeleccionArchivos.SetTitle("Selección de fichero PNG de texturas");
                dialogoSeleccionArchivos.SetTypeFilters({ ".png" });

                dialogoSeleccionArchivos.Display();

                if(dialogoSeleccionArchivos.HasSelected())
                {
                    // Añadimos el modelo a la escena
                    *rutaTexturaParaCargar = dialogoSeleccionArchivos.GetSelected().string();
                    *hayCargaTextura = true;

                    // Limpiamos la selección
                    dialogoSeleccionArchivos.ClearSelected();
                }

                // --- BOTÓN DE MODO DE VISUALIZACIÓN --
                int clickedPosVisualizacion = 0;
                if (ImGui::Button("Cambiar modo de visualización"))
                    clickedPosVisualizacion++;
                if (clickedPosVisualizacion & 1)
                {
                    *cambiarModoVisualizacion = true;
                    // Con estas líneas podríamos incluir feedback visual por pantalla
                    // ImGui::SameLine();
                    // ImGui::Text("Modo de visualización cambiado");
                }


            }
        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();

    }

    /**
     * Dibuja la ventana de adición de nuevas luces.
     * @param tipoLuz Puntero a objeto TipoLuz que será alterado desde la función si el usuario cambia el tipo de luz a insertar
     * @param propiedadesLuz Puntero a clase PropiedadesLuz que contendrá la información sobre la luz a añadir.
     * @param hayAdicion Puntero a booleano que la función pondrá a True si el usuario ha elegido añadir una luz
     */
    void GUI::dibujar_ventana_anadir_luces(TipoLuz *tipoLuz, PropiedadesLuz *propiedadesLuz, bool* hayAdicion) {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (350, 10), ImGuiCond_Once );

        if ( ImGui::Begin("Añadir luces")){
            ImGui::SetWindowSize(ImVec2 (300, 300));

            // La ventana está desplegada
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // Pintamos los controles

            // --- ELECCIÓN DE TIPO DE LUZ ---
            bool _changedM;
            int indice_seleccionado;
            // "Traducimos" de enum a entero según el orden en el que los tipos de luces aparecen en el selector
            switch (*tipoLuz) {
                case Ambiental:
                    indice_seleccionado = 0;
                    break;
                case Puntual:
                    indice_seleccionado = 1;
                    break;
                case Direccional:
                    indice_seleccionado = 2;
                    break;
                case Focal:
                    indice_seleccionado = 3;
                    break;
                default:
                    indice_seleccionado = 1; // Si ocurre algún error elegimos la puntual por defecto
                    break;
            }

            // Pintamos el selector de tipo de luz
            if ( _changedM = ImGui::Combo ( "##Tipo de luz", (int*)&indice_seleccionado,
                "Ambiental\0Puntual\0Direccional\0Focal\0\0" ) ) {
            }

            // Pintamos las instrucciones y marcamos el movimiento en el puntero
            switch (indice_seleccionado) {
                case 0: {
                    *tipoLuz = Ambiental;

                    // Intensidad de la luz (Ia)
                    float fIntensidadLuz[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->ia)[0],
                        (propiedadesLuz->ia)[1],
                        (propiedadesLuz->ia)[2]
                    };
                    ImGui::ColorEdit3("Ia", fIntensidadLuz);
                    (propiedadesLuz->ia)[0] = fIntensidadLuz[0];
                    (propiedadesLuz->ia)[1] = fIntensidadLuz[1];
                    (propiedadesLuz->ia)[2] = fIntensidadLuz[2];
                    break;
                }
                case 1: {
                    *tipoLuz = Puntual;

                    // Posición de la luz
                    ImGui::Text("Pos X: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##x", &propiedadesLuz->pos[0] );

                    ImGui::Text("Pos Y: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##y", &propiedadesLuz->pos[1] );

                    ImGui::Text("Pos Z: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##z", &propiedadesLuz->pos[2] );


                    // Intensidad difusa (Id)
                    float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->id)[0],
                        (propiedadesLuz->id)[1],
                        (propiedadesLuz->id)[2]
                    };
                    ImGui::ColorEdit3("Id", fIntensidadDifusa);
                    (propiedadesLuz->id)[0] = fIntensidadDifusa[0];
                    (propiedadesLuz->id)[1] = fIntensidadDifusa[1];
                    (propiedadesLuz->id)[2] = fIntensidadDifusa[2];

                    // Intensidad especular (Is)
                    float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->is)[0],
                        (propiedadesLuz->is)[1],
                        (propiedadesLuz->is)[2]
                    };
                    ImGui::ColorEdit3("Is", fIntensidadEspecular);
                    (propiedadesLuz->is)[0] = fIntensidadEspecular[0];
                    (propiedadesLuz->is)[1] = fIntensidadEspecular[1];
                    (propiedadesLuz->is)[2] = fIntensidadEspecular[2];

                    break;
                }
                case 2: {
                    *tipoLuz = Direccional;

                    // Dirección de la luz
                    ImGui::Text("Dir X: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##x", &propiedadesLuz->dir[0] );

                    ImGui::Text("Dir Y: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##y", &propiedadesLuz->dir[1] );

                    ImGui::Text("Dir Z: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##z", &propiedadesLuz->dir[2] );

                    // Intensidad difusa (Id)
                    float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->id)[0],
                        (propiedadesLuz->id)[1],
                        (propiedadesLuz->id)[2]
                    };
                    ImGui::ColorEdit3("Id", fIntensidadDifusa);
                    (propiedadesLuz->id)[0] = fIntensidadDifusa[0];
                    (propiedadesLuz->id)[1] = fIntensidadDifusa[1];
                    (propiedadesLuz->id)[2] = fIntensidadDifusa[2];

                    // Intensidad especular (Is)
                    float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->is)[0],
                        (propiedadesLuz->is)[1],
                        (propiedadesLuz->is)[2]
                    };
                    ImGui::ColorEdit3("Is", fIntensidadEspecular);
                    (propiedadesLuz->is)[0] = fIntensidadEspecular[0];
                    (propiedadesLuz->is)[1] = fIntensidadEspecular[1];
                    (propiedadesLuz->is)[2] = fIntensidadEspecular[2];
                    break;
                }
                case 3: {
                    *tipoLuz = Focal;

                    // Posición de la luz
                    ImGui::Text("Pos X: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##x", &propiedadesLuz->pos[0] );

                    ImGui::Text("Pos Y: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##y", &propiedadesLuz->pos[1] );

                    ImGui::Text("Pos Z: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##z", &propiedadesLuz->pos[2] );

                    // Dirección de la luz
                    ImGui::Text("Dir X: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##xx", &propiedadesLuz->dir[0] );

                    ImGui::Text("Dir Y: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##yy", &propiedadesLuz->dir[1] );

                    ImGui::Text("Dir Z: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##zz", &propiedadesLuz->dir[2] );

                    // Ángulo de apertura (gamma)
                    ImGui::Text("Gamma: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##g", &propiedadesLuz->gamma );

                    // Intensidad difusa (Id)
                    float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->id)[0],
                        (propiedadesLuz->id)[1],
                        (propiedadesLuz->id)[2]
                    };
                    ImGui::ColorEdit3("Id", fIntensidadDifusa);
                    (propiedadesLuz->id)[0] = fIntensidadDifusa[0];
                    (propiedadesLuz->id)[1] = fIntensidadDifusa[1];
                    (propiedadesLuz->id)[2] = fIntensidadDifusa[2];

                    // Intensidad especular (Is)
                    float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->is)[0],
                        (propiedadesLuz->is)[1],
                        (propiedadesLuz->is)[2]
                    };
                    ImGui::ColorEdit3("Is", fIntensidadEspecular);
                    (propiedadesLuz->is)[0] = fIntensidadEspecular[0];
                    (propiedadesLuz->is)[1] = fIntensidadEspecular[1];
                    (propiedadesLuz->is)[2] = fIntensidadEspecular[2];

                    break;
                }
                default: {
                    // Si ha habido algún error pintamos los controles de puntual
                    *tipoLuz = Puntual;

                    // Posición de la luz
                    ImGui::Text("Pos X: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##x", &propiedadesLuz->pos[0] );

                    ImGui::Text("Pos Y: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##y", &propiedadesLuz->pos[1] );

                    ImGui::Text("Pos Z: ");
                    ImGui::SameLine();
                    ImGui::InputFloat ( "##z", &propiedadesLuz->pos[2] );


                    // Intensidad difusa (Id)
                    float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->id)[0],
                        (propiedadesLuz->id)[1],
                        (propiedadesLuz->id)[2]
                    };
                    ImGui::ColorEdit3("Id", fIntensidadDifusa);
                    (propiedadesLuz->id)[0] = fIntensidadDifusa[0];
                    (propiedadesLuz->id)[1] = fIntensidadDifusa[1];
                    (propiedadesLuz->id)[2] = fIntensidadDifusa[2];

                    // Intensidad especular (Is)
                    float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                        (propiedadesLuz->is)[0],
                        (propiedadesLuz->is)[1],
                        (propiedadesLuz->is)[2]
                    };
                    ImGui::ColorEdit3("Is", fIntensidadEspecular);
                    (propiedadesLuz->is)[0] = fIntensidadEspecular[0];
                    (propiedadesLuz->is)[1] = fIntensidadEspecular[1];
                    (propiedadesLuz->is)[2] = fIntensidadEspecular[2];

                    break;
                }
            }

            // Botón de añadir luz
            int clickedPos = 0;
            if (ImGui::Button("Añadir luz"))
                clickedPos++;
            if (clickedPos & 1)
            {
                *hayAdicion = true;
                // Con estas líneas podríamos incluir feedback visual por pantalla
                // ImGui::SameLine();
                // ImGui::Text("Modelo cargado");
            }

        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();
    }

    /**
     * Dibuja la ventana de gestión de luces en escena
     * @param hayBorradoGlobal Puntero a booleano que pondremos a True cuando el usuario haya seleccionado borrar todas las luces de la escena
     * @param nombresLuces Vector de cadenas de caracteres que se mostrarán como luces para seleccionar
     * @param indiceLuzSeleccionada Puntero a entero cuyo valor variaremos según la luz que el usuario elija
     * @param hayBorradoParticular Puntero a booleano que pondremos a True cuando el usuario haya seleccionado borrar una de las luces de la escena
     * @param propiedadesLuzSeleccionada Puntero a PropiedadesLuz cuyo valor variaremos según las propiedades que el usuario seleccione
     * @param tipoLuzSeleccionada Tipo de luz de la que se encuentra en la posición indiceLuzSeleccionada en la ED de luces en la escena.
     */
    void GUI::dibujar_ventana_gestion_luces(bool *hayBorradoGlobal, std::vector<std::string> nombresLuces,
                                            int* indiceLuzSeleccionada, bool* hayBorradoParticular, PropiedadesLuz* propiedadesLuzSeleccionada,
                                            TipoLuz tipoLuzSeleccionada) {
        // Indicamos la posición de la ventana que vamos a dibujar
        ImGui::SetNextWindowPos ( ImVec2 (350, 500), ImGuiCond_Once );
        if ( ImGui::Begin("Gestión de luces")){
            ImGui::SetWindowSize(ImVec2 (300, 300));

            // La ventana está desplegada
            ImGui::SetWindowFontScale ( 1.0f ); // Escalamos el texto si fuera necesario

            // --- BOTÓN DE BORRADO DE TODAS LAS LUCES --
            int clickedPos = 0;
            if (ImGui::Button("Borrar todas las luces"))
                clickedPos++;
            if (clickedPos & 1) {
                *hayBorradoGlobal = true;
            }

            // --- SELECTOR DE LUZ ---
            if (nombresLuces.empty()) {
                // Si no hay luces para seleccionar, no mostramos opciones
                ImGui::Text("Añada luces para acceder a estas opciones");
            } else {
                // Si sí hay modelos, mostramos opciones
                // Variables necesarias para el selector de modelo
                bool changedMRutaModelo;

                // Si no hay una luz seleccionada, cogemos la primera de la lista
                if (*indiceLuzSeleccionada == -1) {
                    *indiceLuzSeleccionada = 0;
                }

                // Creamos el combo selector como tal
                if (ImGui::BeginCombo("##Luz", nombresLuces[*indiceLuzSeleccionada].c_str(), 0)) {
                    for (int i = 0; i < nombresLuces.size(); ++i) {
                        const bool isSelected = (*indiceLuzSeleccionada == i);
                        if (ImGui::Selectable(nombresLuces[i].c_str(), isSelected)) {
                            *indiceLuzSeleccionada = i;
                        }

                        if (isSelected) {
                            ImGui::SetItemDefaultFocus();
                        }
                    }
                    ImGui::EndCombo();
                }

                // -- CONTROLES PARA LA LUZ SELECCIONADA --
                // Editor de propiedades para la luz seleccionada
                switch (tipoLuzSeleccionada) {
                    case PAG::Ambiental: {
                        // Luz ambiental
                        // Intensidad de la luz (Ia)
                        float fIntensidadLuz[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->ia)[0],
                            (propiedadesLuzSeleccionada->ia)[1],
                            (propiedadesLuzSeleccionada->ia)[2]
                        };
                        ImGui::ColorEdit3("Ia", fIntensidadLuz);
                        (propiedadesLuzSeleccionada->ia)[0] = fIntensidadLuz[0];
                        (propiedadesLuzSeleccionada->ia)[1] = fIntensidadLuz[1];
                        (propiedadesLuzSeleccionada->ia)[2] = fIntensidadLuz[2];
                        break;
                    }
                    case PAG::Puntual: {
                        // Luz Puntual

                        // Posición de la luz
                        ImGui::Text("Pos X: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##x", &propiedadesLuzSeleccionada->pos[0] );

                        ImGui::Text("Pos Y: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##y", &propiedadesLuzSeleccionada->pos[1] );

                        ImGui::Text("Pos Z: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##z", &propiedadesLuzSeleccionada->pos[2] );


                        // Intensidad difusa (Id)
                        float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->id)[0],
                            (propiedadesLuzSeleccionada->id)[1],
                            (propiedadesLuzSeleccionada->id)[2]
                        };
                        ImGui::ColorEdit3("Id", fIntensidadDifusa);
                        (propiedadesLuzSeleccionada->id)[0] = fIntensidadDifusa[0];
                        (propiedadesLuzSeleccionada->id)[1] = fIntensidadDifusa[1];
                        (propiedadesLuzSeleccionada->id)[2] = fIntensidadDifusa[2];

                        // Intensidad especular (Is)
                        float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->is)[0],
                            (propiedadesLuzSeleccionada->is)[1],
                            (propiedadesLuzSeleccionada->is)[2]
                        };
                        ImGui::ColorEdit3("Is", fIntensidadEspecular);
                        (propiedadesLuzSeleccionada->is)[0] = fIntensidadEspecular[0];
                        (propiedadesLuzSeleccionada->is)[1] = fIntensidadEspecular[1];
                        (propiedadesLuzSeleccionada->is)[2] = fIntensidadEspecular[2];

                        break;
                    }
                    case PAG::Direccional: {
                        // Luz direccional
                        // Dirección de la luz
                        ImGui::Text("Dir X: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##x", &propiedadesLuzSeleccionada->dir[0] );

                        ImGui::Text("Dir Y: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##y", &propiedadesLuzSeleccionada->dir[1] );

                        ImGui::Text("Dir Z: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##z", &propiedadesLuzSeleccionada->dir[2] );

                        // Intensidad difusa (Id)
                        float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->id)[0],
                            (propiedadesLuzSeleccionada->id)[1],
                            (propiedadesLuzSeleccionada->id)[2]
                        };
                        ImGui::ColorEdit3("Id", fIntensidadDifusa);
                        (propiedadesLuzSeleccionada->id)[0] = fIntensidadDifusa[0];
                        (propiedadesLuzSeleccionada->id)[1] = fIntensidadDifusa[1];
                        (propiedadesLuzSeleccionada->id)[2] = fIntensidadDifusa[2];

                        // Intensidad especular (Is)
                        float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->is)[0],
                            (propiedadesLuzSeleccionada->is)[1],
                            (propiedadesLuzSeleccionada->is)[2]
                        };
                        ImGui::ColorEdit3("Is", fIntensidadEspecular);
                        (propiedadesLuzSeleccionada->is)[0] = fIntensidadEspecular[0];
                        (propiedadesLuzSeleccionada->is)[1] = fIntensidadEspecular[1];
                        (propiedadesLuzSeleccionada->is)[2] = fIntensidadEspecular[2];
                        break;
                    }
                    case PAG::Focal: {
                        // Luz focal

                        // Posición de la luz
                        ImGui::Text("Pos X: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##x", &propiedadesLuzSeleccionada->pos[0] );

                        ImGui::Text("Pos Y: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##y", &propiedadesLuzSeleccionada->pos[1] );

                        ImGui::Text("Pos Z: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##z", &propiedadesLuzSeleccionada->pos[2] );

                        // Dirección de la luz
                        ImGui::Text("Dir X: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##xx", &propiedadesLuzSeleccionada->dir[0] );

                        ImGui::Text("Dir Y: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##yy", &propiedadesLuzSeleccionada->dir[1] );

                        ImGui::Text("Dir Z: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##zz", &propiedadesLuzSeleccionada->dir[2] );

                        // Ángulo de apertura (gamma)
                        ImGui::Text("Gamma: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##g", &propiedadesLuzSeleccionada->gamma );

                        // Intensidad difusa (Id)
                        float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->id)[0],
                            (propiedadesLuzSeleccionada->id)[1],
                            (propiedadesLuzSeleccionada->id)[2]
                        };
                        ImGui::ColorEdit3("Id", fIntensidadDifusa);
                        (propiedadesLuzSeleccionada->id)[0] = fIntensidadDifusa[0];
                        (propiedadesLuzSeleccionada->id)[1] = fIntensidadDifusa[1];
                        (propiedadesLuzSeleccionada->id)[2] = fIntensidadDifusa[2];

                        // Intensidad especular (Is)
                        float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->is)[0],
                            (propiedadesLuzSeleccionada->is)[1],
                            (propiedadesLuzSeleccionada->is)[2]
                        };
                        ImGui::ColorEdit3("Is", fIntensidadEspecular);
                        (propiedadesLuzSeleccionada->is)[0] = fIntensidadEspecular[0];
                        (propiedadesLuzSeleccionada->is)[1] = fIntensidadEspecular[1];
                        (propiedadesLuzSeleccionada->is)[2] = fIntensidadEspecular[2];

                        break;
                }
                default: {
                        // Si ha habido algún error pintamos los controles de puntual

                        // Posición de la luz
                        ImGui::Text("Pos X: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##x", &propiedadesLuzSeleccionada->pos[0] );

                        ImGui::Text("Pos Y: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##y", &propiedadesLuzSeleccionada->pos[1] );

                        ImGui::Text("Pos Z: ");
                        ImGui::SameLine();
                        ImGui::InputFloat ( "##z", &propiedadesLuzSeleccionada->pos[2] );


                        // Intensidad difusa (Id)
                        float fIntensidadDifusa[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->id)[0],
                            (propiedadesLuzSeleccionada->id)[1],
                            (propiedadesLuzSeleccionada->id)[2]
                        };
                        ImGui::ColorEdit3("Id", fIntensidadDifusa);
                        (propiedadesLuzSeleccionada->id)[0] = fIntensidadDifusa[0];
                        (propiedadesLuzSeleccionada->id)[1] = fIntensidadDifusa[1];
                        (propiedadesLuzSeleccionada->id)[2] = fIntensidadDifusa[2];

                        // Intensidad especular (Is)
                        float fIntensidadEspecular[3] = { // Hay que convertir a array de flotantes para pasarlo a ImGui::ColorEdit3
                            (propiedadesLuzSeleccionada->is)[0],
                            (propiedadesLuzSeleccionada->is)[1],
                            (propiedadesLuzSeleccionada->is)[2]
                        };
                        ImGui::ColorEdit3("Is", fIntensidadEspecular);
                        (propiedadesLuzSeleccionada->is)[0] = fIntensidadEspecular[0];
                        (propiedadesLuzSeleccionada->is)[1] = fIntensidadEspecular[1];
                        (propiedadesLuzSeleccionada->is)[2] = fIntensidadEspecular[2];

                        break;
                    }
                }

                // Botón de borrado para la luz seleccionada
                int clickedPos = 0;
                if (ImGui::Button("Borrar"))
                    clickedPos++;
                if (clickedPos & 1) {
                    *hayBorradoParticular = true;
                }




            }

        }
        // Si la ventana no está desplegada, Begin devuelve false
        ImGui::End ();
    }

    /*
     * Añade una cadena de texto a los mensajes de la ventana dedicada a ello
     * @param mensaje: cadena a añadir
     */
    void GUI::anadir_mensaje(std::string mensaje) {
        mensajes.append(mensaje);
    }

    /*
     * Comunica a ImGUI los eventos de pulsado de botones del ratón
     */
    void GUI::evento_boton_raton(int boton, bool pulsado) {
        ImGuiIO& io = ImGui::GetIO ();
        io.AddMouseButtonEvent ( boton, pulsado );
    }

    /*
     * Comunica a ImGUI los eventos de movimiento del ratón
     *
     */
    void GUI::evento_movimiento_raton(double x, double y) {
        ImGuiIO& io = ImGui::GetIO ();
        io.AddMousePosEvent(x, y);
    }
} // PAG