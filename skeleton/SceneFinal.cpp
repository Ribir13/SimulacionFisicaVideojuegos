#include "SceneFinal.h"
#include "Practica5/EscenaSolidosRigidos.h"

extern EscenaSolidosRigidos gEscenaP5;

void SceneFinal::init() {
    system = gEscenaP5.getSystem();
    system->activarGravedad(true);
    gun = new ProyectileGun(gEscenaP5.getPhysics(), gEscenaP5.getScene(), system);
    gun->setVar(0.5f, 300.0f, 100.0f, 1.0f, 2.5f);

    spawnTimer = 0.0f;
    nextSpawn = randomInterval(spawnIntervalMin, spawnIntervalMax);
}

void SceneFinal::update(double dt) {
    spawnTimer += dt;
    if (spawnTimer >= nextSpawn) {
        spawnTimer = 0.0f;
        nextSpawn = randomInterval(spawnIntervalMin, spawnIntervalMax);
        spawnTarget(randomInterval(0.0f, 2.0f) < 1.0f);//para elegir si se envia por la izquierda o por la derecha
    }
}

void SceneFinal::cleanup() {
    delete gun;
    gun = nullptr;
    if (gEscenaP5.getSystem()) {
        gEscenaP5.getSystem()->clear();
    }
    system = nullptr;
}

void SceneFinal::handleMouseCallback(float x, float y, const physx::PxTransform& cameraTransform) {
    gun->shoot(static_cast<int>(x), static_cast<int>(y), cameraTransform);
}

float SceneFinal::randomInterval(float min, float max) {
    std::uniform_real_distribution<float> val(min, max);
    return val(rand);
}

void SceneFinal::spawnTarget(bool fromLeft)
{
    float width = glutGet(GLUT_WINDOW_WIDTH);
    float height = glutGet(GLUT_WINDOW_HEIGHT);

    //Ejes camara
    PxTransform camera = GetCamera()->getTransform();
    PxVec3 pos = camera.p;
    PxVec3 forward = camera.q.rotate(PxVec3(0.0f, 0.0f, -1.0f));
    PxVec3 right = forward.cross(PxVec3(0.0f, 1.0f, 0.0f)).getNormalized();
    PxVec3 up = right.cross(forward);

    //distancias
    float distance;
    if (fromLeft) {
        distance = obsDistance;
    }
    else {
        distance = obsDistance + 8.0f;
    }
    float fov = PxPi / 3.0f;
    float aspect = width / height;
    float t = tanf(fov / 2.0f);

    float halfHeight = distance * t;
    float halfWidth = halfHeight * aspect;

    float side;
    if (fromLeft) {
        side = -1.0f;
    }
    else {
        side = 1.0f;
    }
    float startHeight = randomInterval(-0.8f, -0.3f);
    float peakHeight = randomInterval(0.2f, 0.8f);

    PxVec3 start = pos + forward * distance + right * (side * halfWidth) + up * (halfHeight * startHeight);

    //estimacino de velocidades para que cubra toda la pantalla haciendo parabola
    float gravity = 9.8f;
    float velY = sqrtf(2.0f * gravity * (peakHeight - startHeight) * halfHeight);
    float flightTime = 2.0f * velY / gravity;
    flightTime *= randomInterval(0.75f, 1.25f);//para añadir algo de aleatoriedad
    float velX = 2.0f * (halfWidth + obsFrisbeeSize.x) / flightTime;

    PxVec3 velocity = right * (velX * (-side)) + PxVec3(0.0f, velY, 0.0f);

    SolidoRigido* obs = SistemaSolidoRigido::crearCajaDinamica(gEscenaP5.getPhysics(), gEscenaP5.getScene(), PxTransform(start), 
        obsFrisbeeSize, obsDensity, Vector4(1.0f, 0.3f, 0.0f, 1.0f), obsLifeTime);

    obs->comprobarDinamico()->setLinearVelocity(velocity);
    system->agregar(obs);
}