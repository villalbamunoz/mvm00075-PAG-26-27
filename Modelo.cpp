#include "Modelo.h"

#include <iostream>
#include <stdexcept>
#include <glm/gtx/transform.hpp>


namespace PAG {
    Modelo::~Modelo() {}

    void Modelo::liberarRecursos() {
        if ( idVBOcoordenadasGeometricas != 0 )
        { glDeleteBuffers ( 1, &idVBOcoordenadasGeometricas );
        }
        if ( idVBOnormales != 0 )
        { glDeleteBuffers ( 1, &idVBOnormales );
        }
        if ( idVBOcoordenadasTextura != 0 )
        { glDeleteBuffers ( 1, &idVBOcoordenadasTextura );
        }
        if ( idIBO != 0 )
        { glDeleteBuffers ( 1, &idIBO );
        }
        if ( idVAO != 0 )
        { glDeleteVertexArrays ( 1, &idVAO );
        }

        glDeleteTextures(1, &idTextura);
        delete programShader;
    }

    /**
     * Añade una transformación de escalado a la matriz de transformación y modelado del modelo
     * @param agrandar Booleano que indica si aumentaremos o reduciremos el tamaño del modelo
     * @param proporcion Flotante que indica cuanta transformación aplicaremos
     */
    void Modelo::escalar(bool agrandar,  glm::float32 proporcion) {
        if (agrandar) {
            matrizTransformacionModelado = glm::scale(matrizTransformacionModelado,
                glm::vec3(proporcion, proporcion, proporcion));
        } else {
            matrizTransformacionModelado = glm::scale(matrizTransformacionModelado,
                glm::vec3(proporcion, proporcion, proporcion));
        }
    }

    /**
     * Añade una transformación de rotación sobre el eje X del modelo a la matriz de transformación y modelado del modelo
     * @param sentido Booleano que indica si rotamos en positivo o negativo sobre el eje
     * @param grados Flotante que indica cuantos grados rotaremos
     */
    void Modelo::rotarSobreEjeX(bool sentido, glm::float32 grados) {
         /*Si queremos rotar un modelo tomando como centro de rotación un punto p arbitrario en el espacio,
         *deberemos en primer lugar trasladar el modelo utilizando como vector de traslación (O - p), siendo O el
         *origen de coordenadas. Una vez hecha esta traslación, aplicaremos la rotación, y finalmente, volveremos a
         *trasladar el modelo utilizando como vector de traslación (p - O).*/

        // Matriz de traslación (O - p): Movemos el centro del objeto al origen
        glm::mat4 mTraslacion1 = glm::translate( glm::vec3(0,0,0) - puntoPosModelo);

        // Matriz de rotación
        glm::float32 radianesRotacion = glm::radians(grados);
        if (!sentido) {
            radianesRotacion = -radianesRotacion;
        }
        glm::mat4 matrizRotacion= glm::rotate(radianesRotacion, glm::vec3({1,0,0}));

        // Matriz de traslación (p - 0): Devolvemos el centro del objeto a su posición inicial
        glm::mat4 mTraslacion2 = glm::translate( puntoPosModelo - glm::vec3(0,0,0));

        // Multiplicamos las matrices en el orden inverso al que se van a aplicar
        glm::mat4 mFinal = mTraslacion2 * matrizRotacion * mTraslacion1;

        // Combinamos la matriz final con la de transformación y modelado actual
        matrizTransformacionModelado = mFinal * matrizTransformacionModelado;

        // Actualizamos el punto centro del objeto
        puntoPosModelo = mFinal * glm::vec4(puntoPosModelo, 1.0f);

    }


    /**
     * Añade una transformación de rotación sobre el eje Y del modelo a la matriz de transformación y modelado del modelo
     * @param sentido Booleano que indica si rotamos en positivo o negativo sobre el eje
     * @param grados Flotante que indica cuantos grados rotaremos
     */
    void Modelo::rotarSobreEjeY(bool sentido, glm::float32 grados) {
        /*Si queremos rotar un modelo tomando como centro de rotación un punto p arbitrario en el espacio,
          *deberemos en primer lugar trasladar el modelo utilizando como vector de traslación (O - p), siendo O el
          *origen de coordenadas. Una vez hecha esta traslación, aplicaremos la rotación, y finalmente, volveremos a
          *trasladar el modelo utilizando como vector de traslación (p - O).*/

        // Matriz de traslación (O - p): Movemos el centro del objeto al origen
        glm::mat4 mTraslacion1 = glm::translate( glm::vec3(0,0,0) - puntoPosModelo);

        // Matriz de rotación
        glm::float32 radianesRotacion = glm::radians(grados);
        if (!sentido) {
            radianesRotacion = -radianesRotacion;
        }
        glm::mat4 matrizRotacion= glm::rotate(radianesRotacion, glm::vec3({0,1,0}));

        // Matriz de traslación (p - 0): Devolvemos el centro del objeto a su posición inicial
        glm::mat4 mTraslacion2 = glm::translate( puntoPosModelo - glm::vec3(0,0,0));

        // Multiplicamos las matrices en el orden inverso al que se van a aplicar
        glm::mat4 mFinal = mTraslacion2 * matrizRotacion * mTraslacion1;

        // Combinamos la matriz final con la de transformación y modelado actual
        matrizTransformacionModelado = mFinal * matrizTransformacionModelado;

        // Actualizamos el punto centro del objeto
        puntoPosModelo = mFinal * glm::vec4(puntoPosModelo, 1.0f);
    }

    /**
     * Añade una transformación de rotación sobre el eje Z del modelo a la matriz de transformación y modelado del modelo
     * @param sentido Booleano que indica si rotamos en positivo o negativo sobre el eje
     * @param grados Flotante que indica cuantos grados rotaremos
     */
    void Modelo::rotarSobreEjeZ(bool sentido, glm::float32 grados) {
        /*Si queremos rotar un modelo tomando como centro de rotación un punto p arbitrario en el espacio,
         *deberemos en primer lugar trasladar el modelo utilizando como vector de traslación (O - p), siendo O el
         *origen de coordenadas. Una vez hecha esta traslación, aplicaremos la rotación, y finalmente, volveremos a
         *trasladar el modelo utilizando como vector de traslación (p - O).*/

        // Matriz de traslación (O - p): Movemos el centro del objeto al origen
        glm::mat4 mTraslacion1 = glm::translate( glm::vec3(0,0,0) - puntoPosModelo);

        // Matriz de rotación
        glm::float32 radianesRotacion = glm::radians(grados);
        if (!sentido) {
            radianesRotacion = -radianesRotacion;
        }
        glm::mat4 matrizRotacion= glm::rotate(radianesRotacion, glm::vec3({0,0,1}));

        // Matriz de traslación (p - 0): Devolvemos el centro del objeto a su posición inicial
        glm::mat4 mTraslacion2 = glm::translate( puntoPosModelo - glm::vec3(0,0,0));

        // Multiplicamos las matrices en el orden inverso al que se van a aplicar
        glm::mat4 mFinal = mTraslacion2 * matrizRotacion * mTraslacion1;

        // Combinamos la matriz final con la de transformación y modelado actual
        matrizTransformacionModelado = mFinal * matrizTransformacionModelado;

        // Actualizamos el punto centro del objeto
        puntoPosModelo = mFinal * glm::vec4(puntoPosModelo, 1.0f);
    }

    /**
     * Añade una transformación de traslación sobre el eje X del sistema de coordenadas global a la matriz de transformación y modelado del modelo
     * @param sentido Booleano que indica si nos movemos en positivo o negativo sobre el eje
     * @param distancia Flotante que indica cuanto avanzaremos en el eje
     */
    void Modelo::trasladarEnEjeX(bool sentido, glm::float32 distancia) {
        if (sentido) {
            glm::mat4 matrizTraslacion = glm::translate(glm::vec3(distancia,0,0));

            // Aplicamos la traslación tanto a la matriz de modelado como al punto de posición
            matrizTransformacionModelado = matrizTraslacion * matrizTransformacionModelado;
            puntoPosModelo = matrizTraslacion * glm::vec4(puntoPosModelo, 1.0f);
        } else {
            glm::mat4 matrizTraslacion = glm::translate(glm::vec3(-distancia,0,0));

            // Aplicamos la traslación tanto a la matriz de modelado como al punto de posición
            matrizTransformacionModelado = matrizTraslacion * matrizTransformacionModelado;
            puntoPosModelo = matrizTraslacion * glm::vec4(puntoPosModelo, 1.0f);
        }
    }

    /**
     * Añade una transformación de traslación sobre el eje X del sistema de coordenadas global a la matriz de transformación y modelado del modelo
     * @param sentido Booleano que indica si nos movemos en positivo o negativo sobre el eje
     * @param distancia Flotante que indica cuanto avanzaremos en el eje
     */
    void Modelo::trasladarEnEjeY(bool sentido, glm::float32 distancia) {
        if (sentido) {
            glm::mat4 matrizTraslacion = glm::translate(glm::vec3(0,distancia,0));

            // Aplicamos la traslación tanto a la matriz de modelado como al punto de posición
            matrizTransformacionModelado = matrizTraslacion * matrizTransformacionModelado;
            puntoPosModelo = matrizTraslacion * glm::vec4(puntoPosModelo, 1.0f);
        } else {
            glm::mat4 matrizTraslacion = glm::translate(glm::vec3(0,-distancia,0));

            // Aplicamos la traslación tanto a la matriz de modelado como al punto de posición
            matrizTransformacionModelado = matrizTraslacion * matrizTransformacionModelado;
            puntoPosModelo = matrizTraslacion * glm::vec4(puntoPosModelo, 1.0f);
        }
    }

    /**
    * Añade una transformación de traslación sobre el eje X del sistema de coordenadas global a la matriz de transformación y modelado del modelo
    * @param sentido Booleano que indica si nos movemos en positivo o negativo sobre el eje
    * @param distancia Flotante que indica cuanto avanzaremos en el eje
    */
    void Modelo::trasladarEnEjeZ(bool sentido, glm::float32 distancia) {
        if (sentido) {
            glm::mat4 matrizTraslacion = glm::translate(glm::vec3(0,0, distancia));

            // Aplicamos la traslación tanto a la matriz de modelado como al punto de posición
            matrizTransformacionModelado = matrizTraslacion * matrizTransformacionModelado;
            puntoPosModelo = matrizTraslacion * glm::vec4(puntoPosModelo, 1.0f);
        } else {
            glm::mat4 matrizTraslacion = glm::translate(glm::vec3(0,0, -distancia));

            // Aplicamos la traslación tanto a la matriz de modelado como al punto de posición
            matrizTransformacionModelado = matrizTraslacion * matrizTransformacionModelado;
            puntoPosModelo = matrizTraslacion * glm::vec4(puntoPosModelo, 1.0f);
        }
    }

    /**
     * A partir del atributo nombreShaders crea el objeto ProgramShader que usaremos para renderizar el modelo
     */
    void Modelo::creaShaderProgram() {
        // Obtenemos los nombres de los shaders
        std::string nombre_vs;
        std::string nombre_fs;

        // Un nombre puede ser ../pag03-vs.glsl
        nombre_vs.append("../");
        nombre_fs.append("../");
        nombre_vs.append(nombreShaders);
        nombre_fs.append(nombreShaders);
        nombre_vs.append("-vs.glsl");
        nombre_fs.append("-fs.glsl");

        // Creamos los shaders
        programShader = new ProgramShader();
        programShader->cargarVertexShader(nombre_vs);
        programShader->cargarFragmentShader(nombre_fs);
        programShader->crearProgramShader();
    }

    /**
     * Procesa un nodo durante la carga del modelo con Assimp
     * @param nodo Puntero al nodo a procesar
     * @param escena Puntero a la escena donde nos encontramos
     */
    void Modelo::procesarNodo(aiNode *nodo, const aiScene *escena) {
        for(unsigned int i = 0; i < nodo->mNumMeshes; i++) {
            // Procesamos la única mesh del nodo, pues trabajamos con modelos que tienen una sola mesh
            aiMesh *mesh = escena->mMeshes[nodo->mMeshes[i]];

            for(unsigned int j = 0; j < mesh->mNumVertices; j++) {
                // Procesamos las coordenadas de posición y normales del vector, introduciéndolas en
                // las ED correspondientes
                vertices.push_back({ mesh->mVertices[j].x, mesh->mVertices[j].y, mesh->mVertices[j].z});

                // Guardamos una normal por vértice
                normales.push_back({ mesh->mNormals[j].x, mesh->mNormals[j].y, mesh->mNormals[j].z});

                // Guardamos las coordenadas de textura del vértice, si las tiene
                if(mesh->mTextureCoords[j]) // Comprobamos si el modelo tiene coordenadas de textura
                {
                    coordenadasDeTextura.push_back({mesh->mTextureCoords[0][j].x, mesh->mTextureCoords[0][j].y});
                }
                else {
                    // Si no hay coordenadas de textura, se dejan a 0
                    coordenadasDeTextura.push_back(glm::vec2(0.0f, 0.0f));
                }

            }



            // Procesamos los índices
            for(unsigned int k = 0; k < mesh->mNumFaces; k++) {
                aiFace cara = mesh->mFaces[k];
                for(unsigned int j = 0; j < cara.mNumIndices; j++)
                    indices.push_back(cara.mIndices[j]);
            }



        }

        // Hacemos lo mismo para cada hijo del nodo
        for(unsigned int i = 0; i < nodo->mNumChildren; i++) {
            procesarNodo(nodo->mChildren[i], escena);
        }

    }

    /**
     * Carga el modelo indicado en el atributo rutaOBJ usando Assimp
     */
    void Modelo::cargarModelo() {
        Assimp::Importer importador;
        const aiScene* escena = importador.ReadFile ( rutaOBJ,
        aiProcess_JoinIdenticalVertices | aiProcess_Triangulate | aiProcess_GenSmoothNormals);

        if(!escena || escena->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !escena->mRootNode)
        {
            // Lanzamos una excepción con la información adecuada sobre el error
            std::string mensajeError = "Error al importar el modelo: ";
            mensajeError.append(importador.GetErrorString());
            throw std::runtime_error(mensajeError);
        }

        procesarNodo(escena->mRootNode, escena);

        // ------ VAO ------
        // Creamos el VAO y lo enlazamos. A partir de aquí, todas las órdenes se referirían al VAO
        glGenVertexArrays ( 1, &idVAO );
        glBindVertexArray ( idVAO );

        // ------ VBOs ------
        // VBO de coordenadas geométricas
        // Creamos el VBO de coordenadas geométricas y lo enlazamos A partir de aquí, todas las órdenes se refieren a él
        glGenBuffers ( 1, &idVBOcoordenadasGeometricas );
        glBindBuffer ( GL_ARRAY_BUFFER, idVBOcoordenadasGeometricas );

        // Entregamos la información para añadir al VBO el atributo "coordenadas"
        glBufferData ( GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), &vertices.front(), GL_STATIC_DRAW );

        // Indicamos a OpenGL cómo están organizados los datos del atributo "coordenadas" de vértice en el VBO activo
        // Usamos el índice 0 para indicar atributo "coordenadas"
        glVertexAttribPointer ( 0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr );

        // Activamos el atributo coordenadas geométricas almacenado en el VBO
        glEnableVertexAttribArray ( 0 );


        // VBO de normales
        // Creamos el VBO de normales y lo enlazamos A partir de aquí, todas las órdenes se refieren a él
        glGenBuffers ( 1, &idVBOnormales );
        glBindBuffer ( GL_ARRAY_BUFFER, idVBOnormales );

        // Entregamos la información para añadir al VBO el atributo normal
        glBufferData ( GL_ARRAY_BUFFER, normales.size() * sizeof(glm::vec3), &normales.front(), GL_STATIC_DRAW );

        // Indicamos a OpenGL cómo están organizados los datos del atributo normal de vértice en el VBO activo
        // Usamos el índice 1 para indicar atributo normal
        glVertexAttribPointer ( 1, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr );

        // Activamos el atributo normal almacenado en el VBO
        glEnableVertexAttribArray ( 1 );


        // VBO de coordenadas de textura
        // Creamos el VBO de coordenadas de textura y lo enlazamos A partir de aquí, todas las órdenes se refieren a él
        glGenBuffers ( 1, &idVBOcoordenadasTextura );
        glBindBuffer ( GL_ARRAY_BUFFER, idVBOcoordenadasTextura );

        // Entregamos la información para añadir al VBO el atributo normal
        glBufferData ( GL_ARRAY_BUFFER, coordenadasDeTextura.size() * sizeof(glm::vec2), &coordenadasDeTextura.front(), GL_STATIC_DRAW );

        // Indicamos a OpenGL cómo están organizados los datos del atributo normal de vértice en el VBO activo
        // Usamos el índice 2 para indicar atributo coordenadas de textura
        glVertexAttribPointer ( 2, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), nullptr );

        // Activamos el atributo normal almacenado en el VBO
        glEnableVertexAttribArray ( 2 );



        // ------ IBO ------
        // Creamos el IBO y lo enlazamos. A partir de aquí, todas las órdenes se refieren al IBO
        glGenBuffers ( 1, &idIBO );
        glBindBuffer ( GL_ELEMENT_ARRAY_BUFFER, idIBO );

        // Entregamos los índices para llenar el IBO
        glBufferData ( GL_ELEMENT_ARRAY_BUFFER, indices.size()*sizeof(GLuint), &indices.front(), GL_STATIC_DRAW );
    }

    /**
     * Vuelve a renderizar el modelo, pasando los datos oportunos a los shaders y usando la luz dada.
     * @param matrizCompuestaVyP Matriz de visión y proyección a aplicar. Se combina con la de modelado del propio modelo
     * antes de pasarse como uniform a los shaders.
     * @param luz Luz que renderizamos en esta pasado
     */
    void Modelo::refrescarModelo(glm::mat4  matrizCompuestaVyP, Luz luz) {

        // Activamos nuestro shader program
        glUseProgram ( programShader->getIdOpenGL());

        // --- APLICACIÓN DE LUZ (subrutina y uniforms) ---
        luz.aplicarLuz(programShader);


        // --- UNIFORMS DE MATRICES ---
        // Combinamos la matriz compuesta global (cámara) con la específica de este modelo

        // Pasamos la matriz de modelado
        std::string nombreUniformMModelado = "matrizModeladoVision"; // Mismo nombre que hemos puesto en el shader
        GLint posicionUniformMModelado = glGetUniformLocation ( programShader->getIdOpenGL(), nombreUniformMModelado.c_str () );
        if ( posicionUniformMModelado != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniformMatrix4fv ( posicionUniformMModelado, 1, GL_FALSE, &matrizTransformacionModelado[0][0] );
        }

        // Pasamos la matriz de modelado, visión y proyección como uniform al vertex shader
        glm::mat4 matrizFinal = matrizCompuestaVyP * matrizTransformacionModelado;
        std::string nombreUniformMVyP = "matrizModeladoVisionProyeccion"; // Mismo nombre que hemos puesto en el shader
        GLint posicionUniformMVyP = glGetUniformLocation ( programShader->getIdOpenGL(), nombreUniformMVyP.c_str () );
        if ( posicionUniformMVyP != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniformMatrix4fv ( posicionUniformMVyP, 1, GL_FALSE, &matrizFinal[0][0] );
        }




        // --- UNIFORMS DE MATERIAL ---
        // Uniform Ka
        GLint posicionUniformKa = glGetUniformLocation ( programShader->getIdOpenGL(), "Ka" );

        if ( posicionUniformKa != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformKa, 1, &(*material.getPunteroColorAmbiente())[0] );
        }

        // Uniform Kd
        GLint posicionUniformKd = glGetUniformLocation ( programShader->getIdOpenGL(), "Kd" );

        if ( posicionUniformKd != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformKd, 1, &(*material.getPunteroColorDifuso())[0] );
        }

        // Uniform Ks
        GLint posicionUniformKs = glGetUniformLocation ( programShader->getIdOpenGL(), "Ks" );

        if ( posicionUniformKs != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformKs, 1, &(*material.getPunteroColorEspecular())[0] );
        }

        // Uniform expEspecular
        GLint posicionUniformExpEspecular = glGetUniformLocation ( programShader->getIdOpenGL(), "expEspecular" );

        if ( posicionUniformExpEspecular != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform1fv ( posicionUniformExpEspecular, 1, material.getPunteroExpEspecular() );
        }

        // --- VAO e IBO ---
        // Activamos nuestro VAO
        glBindVertexArray (idVAO);

        // Indicamos el IBO a usar
        glBindBuffer ( GL_ELEMENT_ARRAY_BUFFER, idIBO );

        // Comenzamos el proceso de rendering
        glDrawElements ( GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr );

    }

    /**
     * Pasa la imagen encontrada en la ruta que tenemos guardada como textura a OpenGL. Debe ejecutarse una sola vez por imagen de textura,
     * cuando el usuario lo solicite, no en cada refresco de imagen.
     * @param rutaImagenTextura Cadena de caracteres que indica la ruta donde se encuentra la imagen que queremos cargar
     */
    void Modelo::cargarTextura(std::string rutaImagenTextura) {
        std::vector<unsigned char> pixelesImagenTextura;
        unsigned anchoImgTextura = 0;
        unsigned altoImgTextura = 0;
        // --- CARGA DE LA IMAGEN DESDE DISCO ---
        // Carga un archivo png de disco https://lodev.org/lodepng
        unsigned error = lodepng::decode (pixelesImagenTextura, anchoImgTextura, altoImgTextura, rutaImagenTextura);
        if (error)
        { std::string mensaje = "[Modelo::cargarTextura] " + rutaImagenTextura + " no se pudo cargar";
        throw std::runtime_error ( mensaje );
        }
        // La textura se carga del revés, así que vamos a darle la vuelta
        unsigned char *imgPtr = &pixelesImagenTextura[0];
        int numeroDeComponentesDeColor = 4;
        int incrementoAncho = anchoImgTextura * numeroDeComponentesDeColor; // Ancho en bytes
        unsigned char* top = nullptr;
        unsigned char* bot = nullptr;
        unsigned char temp = 0;

        for (int i = 0; i < altoImgTextura / 2; i++)
        { top = imgPtr + i * incrementoAncho;
            bot = imgPtr + (altoImgTextura - i - 1) * incrementoAncho;
            for (int j = 0; j < incrementoAncho; j++)
            { temp = *top;
                *top = *bot;
                *bot = temp;
                ++top;
                ++bot;
            }
        }

        // TODO Borrar
        std::cout <<  ">>>>>>>>> SE HAN CARGADO LAS COORDENADAS de: " << rutaImagenTextura << std::endl;

        for (int i = 0; i < coordenadasDeTextura.size(); ++i) {
            std::cout << coordenadasDeTextura[i].x << coordenadasDeTextura[i].y << std::endl;
        }


        std::cout << std::endl<< std::endl<< std::endl;

        // --- PASO DE LA TEXTURA A OPENGL ---
        // Creación de ED de OpenGL para la textura
        glGenTextures ( 1, &idTextura );

        // Activamos nuestra textura. A partir de aquí, todas las órdenes van referidas a ella
        glBindTexture ( GL_TEXTURE_2D, idTextura );

        // Configuramos como queremos que OpenGL aplique la textura
        // Cómo resolver la minificación. En este caso, le decimos que utilice mipmaps, y que aplique interpolación lineal
        glTexParameteri ( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR );
        // Cómo resolver la magnificación. En este caso, le decimos que utilice mipmaps, y que aplique interpolación lineal
        glTexParameteri ( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR );
        // Cómo pasar de coordenadas de textura a coordenadas en el espacio de la textura en horizontal
        glTexParameteri ( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,  GL_REPEAT );
        // Cómo pasar de coordenadas de textura a coordenadas en el espacio de la textura en vertical
        glTexParameteri ( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,  GL_REPEAT );


        // Transferimos la información de la imagen. En este caso, la imagen está guardada en std::vector _pixels;
        glTexImage2D ( GL_TEXTURE_2D, 0, GL_RGBA, anchoImgTextura, altoImgTextura, 0, GL_RGBA, GL_UNSIGNED_BYTE, (GLvoid*) pixelesImagenTextura.data () );

        // Indicamos a OpenGL que genere los mipmaps para la imagen de textura:
        glGenerateMipmap ( GL_TEXTURE_2D );   // Genera los mipmaps para la textura actualmente activa


    }
} // PAG