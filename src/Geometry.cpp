#include "Geometry.h"

// Pomocnicza funkcja do kostki oœwietlenia
Mesh* Geometry::CreateLightCube() {
    std::vector<GLfloat> v = {
         -0.1f, -0.1f,  0.1f, 0,0,0, 0,0,
          0.1f, -0.1f,  0.1f, 0,0,0, 0,0,
          0.1f,  0.1f,  0.1f, 0,0,0, 0,0,
         -0.1f,  0.1f,  0.1f, 0,0,0, 0,0,
         -0.1f, -0.1f, -0.1f, 0,0,0, 0,0,
          0.1f, -0.1f, -0.1f, 0,0,0, 0,0,
          0.1f,  0.1f, -0.1f, 0,0,0, 0,0,
         -0.1f,  0.1f, -0.1f, 0,0,0, 0,0,
    };

    std::vector<GLuint> i = {
        0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7,
        4, 0, 3, 4, 3, 7, 1, 5, 6, 1, 6, 2,
        3, 2, 6, 3, 6, 7, 4, 5, 1, 4, 1, 0
    };
    return new Mesh(v, i);
}

Mesh* Geometry::CreateRay()
{
    float len = 5.0f;     // D³ugoœæ promienia
    float thick = 0.05f;  // Gruboœæ promienia

    std::vector<GLfloat> vertices = {
        // XYZ                  // NORMAL // UV

        // TRZONEK
        // Góra (0,0,0) - œrodek promienia
        -thick,  0.0f,  thick,   0,0,0, 0,0, // 0
         thick,  0.0f,  thick,   0,0,0, 0,0, // 1
         thick,  0.0f, -thick,   0,0,0, 0,0, // 2
        -thick,  0.0f, -thick,   0,0,0, 0,0, // 3

        // Dó³ (0, -len, 0)
        -thick, -len,   thick,   0,0,0, 0,0, // 4
         thick, -len,   thick,   0,0,0, 0,0, // 5
         thick, -len,  -thick,   0,0,0, 0,0, // 6
        -thick, -len,  -thick,   0,0,0, 0,0, // 7

        // GROT
        // Podstawa grotu 
        -thick * 2, -len,  thick * 2, 0,0,0, 0,0, // 8
         thick * 2, -len,  thick * 2, 0,0,0, 0,0, // 9
         thick * 2, -len, -thick * 2, 0,0,0, 0,0, // 10
        -thick * 2, -len, -thick * 2, 0,0,0, 0,0, // 11

        // Czubek grotu
         0.0f,   -len - 1.0f, 0.0f, 0,0,0, 0,0  // 12
    };

    std::vector<GLuint> indices = {
        // Trzonek (boki)
        0, 1, 5, 0, 5, 4,
        1, 2, 6, 1, 6, 5,
        2, 3, 7, 2, 7, 6,
        3, 0, 4, 3, 4, 7,

        // Grot (podstawa)
        8, 9, 10, 8, 10, 11,

        // Grot (œciany boczne)
        8, 9, 12,
        9, 10, 12,
        10, 11, 12,
        11, 8, 12
    };

    return new Mesh(vertices, indices);
}

Mesh* Geometry::CreateWalls()
{
    // Format: X, Y, Z,  Nx, Ny, Nz,  U, V
    std::vector<GLfloat> vertices = {
        // Przód (Normal 0, 0, 1)
        -0.5f, -0.3f,  0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
         0.5f, -0.3f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,
         0.5f,  0.3f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
        -0.5f,  0.3f,  0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,

        // Ty³ (Normal 0, 0, -1)
        -0.5f, -0.3f, -0.5f,   0.0f, 0.0f, -1.0f,  1.0f, 0.0f,
         0.5f, -0.3f, -0.5f,   0.0f, 0.0f, -1.0f,  0.0f, 0.0f,
         0.5f,  0.3f, -0.5f,   0.0f, 0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f,  0.3f, -0.5f,   0.0f, 0.0f, -1.0f,  1.0f, 1.0f,

        // Lewo (Normal -1, 0, 0)
        -0.5f, -0.3f, -0.5f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        -0.5f, -0.3f,  0.5f,  -1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
        -0.5f,  0.3f,  0.5f,  -1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
        -0.5f,  0.3f, -0.5f,  -1.0f, 0.0f, 0.0f,   0.0f, 1.0f,

        // Prawo (Normal 1, 0, 0)
         0.5f, -0.3f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
         0.5f, -0.3f, -0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
         0.5f,  0.3f, -0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
         0.5f,  0.3f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,
    };

    std::vector<GLuint> indices = {
        0, 1, 2, 0, 2, 3,       // Front
        4, 5, 6, 4, 6, 7,       // Back
        8, 9, 10, 8, 10, 11,    // Left
        12, 13, 14, 12, 14, 15  // Right
    };

    return new Mesh(vertices, indices);
}

Mesh* Geometry::CreateRoof()
{
    float invSqrt2 = 0.707f;

    std::vector<GLfloat> vertices = {
        // XYZ                  // NORMAL (Nx, Ny, Nz)    // UV

        // Lewa po³aæ (Normal: w lewo i do góry)
        -0.6f,  0.0f,  0.7f,   -invSqrt2, invSqrt2, 0.0f,   0.0f, 0.0f,
        -0.6f,  0.0f, -0.7f,   -invSqrt2, invSqrt2, 0.0f,   1.0f, 0.0f,
         0.0f,  0.6f, -0.6f,   -invSqrt2, invSqrt2, 0.0f,   1.0f, 1.0f,
         0.0f,  0.6f,  0.6f,   -invSqrt2, invSqrt2, 0.0f,   0.0f, 1.0f,

         // Prawa po³aæ (Normal: w prawo i do góry)
         0.6f,  0.0f,  0.7f,    invSqrt2, invSqrt2, 0.0f,   0.0f, 0.0f,
         0.6f,  0.0f, -0.7f,    invSqrt2, invSqrt2, 0.0f,   1.0f, 0.0f,
         0.0f,  0.6f, -0.6f,    invSqrt2, invSqrt2, 0.0f,   1.0f, 1.0f,
         0.0f,  0.6f,  0.6f,    invSqrt2, invSqrt2, 0.0f,   0.0f, 1.0f,

         // Przód (Trójk¹t) (Normal: 0, 0, 1)
        -0.6f,  0.0f,  0.7f,    0.0f, 0.0f, 1.0f,           0.0f, 0.0f,
         0.6f,  0.0f,  0.7f,    0.0f, 0.0f, 1.0f,           1.0f, 0.0f,
         0.0f,  0.6f,  0.6f,    0.0f, 0.0f, 1.0f,           0.5f, 1.0f,

         // Ty³ (Trójk¹t) (Normal: 0, 0, -1)
        -0.6f,  0.0f, -0.7f,    0.0f, 0.0f, -1.0f,          0.0f, 0.0f,
         0.6f,  0.0f, -0.7f,    0.0f, 0.0f, -1.0f,          1.0f, 0.0f,
         0.0f,  0.6f, -0.6f,    0.0f, 0.0f, -1.0f,          0.5f, 1.0f,

        //Spód dachu
        // 14. Lewy Przód
        -0.6f,  0.0f,  0.7f,    0.0f, -1.0f, 0.0f,          0.0f, 0.0f,
        // 15. Prawy Przód
        0.6f,  0.0f,  0.7f,    0.0f, -1.0f, 0.0f,          1.0f, 0.0f,
        // 16. Prawy Ty³
        0.6f,  0.0f, -0.7f,    0.0f, -1.0f, 0.0f,          1.0f, 1.0f,
        // 17. Lewy Ty³
       -0.6f,  0.0f, -0.7f,    0.0f, -1.0f, 0.0f,          0.0f, 1.0f
    };

    std::vector<GLuint> indices = {
        0, 2, 1, 0, 3, 2,    
        4, 5, 6, 4, 6, 7,    
        8, 9, 10,               // Przód
        13, 12, 11,             // Ty³
		14, 15, 16, 14, 16, 17  // Spód dachu
    };
    return new Mesh(vertices, indices);
}

Mesh* Geometry::CreateGround(float size, float tiling)
{
    float half = size / 2.0f;
    std::vector<GLfloat> v = {
        // XYZ                 // Normal (0,1,0)   // UV
        -half, 0.0f, -half,    0.0f, 1.0f, 0.0f,   0.0f, tiling,
         half, 0.0f, -half,    0.0f, 1.0f, 0.0f,   tiling, tiling,
        -half, 0.0f,  half,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
         half, 0.0f,  half,    0.0f, 1.0f, 0.0f,   tiling, 0.0f
    };
    std::vector<GLuint> i = { 0, 1, 2, 1, 3, 2 };
    return new Mesh(v, i);
}