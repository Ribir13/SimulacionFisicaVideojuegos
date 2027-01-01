#include "SceneFinal.h"
#include "Practica5/EscenaSolidosRigidos.h"
using namespace std;

extern EscenaSolidosRigidos gEscenaP5;

void SceneFinal::init() {
    system = gEscenaP5.getSystem();
    system->activarGravedad(true);
    gun = new ProyectileGun(gEscenaP5.getPhysics(), gEscenaP5.getScene(), system);
    gun->setVar(0.5f, 300.0f, 100.0f, 1.0f, 2.5f);

    spawnTimer = 0.0f;
    nextSpawn = randomInterval(spawnIntervalMin, spawnIntervalMax);

    score = 0;
    sparks = new ParticleSystem();
    sparkGen = sparks->addGen(1000000.0f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.8f, ParticleGenerator::POINT, 6.0f, 1.0f, 3.0f);
    sparkGen->custom(Particle::ParticleShape::Sphere, Vector4(0.9f, 0.75f, 0.0f, 1.0f), 0.5f);
    sparkGen->setIntegrator(ParticleGenerator::SEMI_EULER);
    sparkGen->setScaling(true);
    gravity = new ForceGravity(-9.8f);
    sparks->addForce(gravity);

    display_text = "Puntos: 0";

    //AGUA
    waterTr = PxTransform(PxVec3(20.0f, 20.0f, 150.0f), PxQuat(PxIdentity));
    PxShape* waterShape = CreateShape(PxBoxGeometry(1000.0f, 0.1f, 1000.0f));
    water = new RenderItem(waterShape, &waterTr, Vector4(0.0f, 0.3f, 0.8f, 1.0f));

    //LLUVIA
    rain = new ParticleSystem();
    rainGen = rain->addGen(0.002f, Vector3D(0.0f, -5.0f, 0.0f), Vector3D(20.0f, 90.0f, 10.0f), 4.0f, ParticleGenerator::POINT, 0.0f);
    rainGen->setSpawnArea(200.0f, 200.0f);
    rainGen->setDist(ParticleGenerator::UNI);
    rainGen->setIntegrator(ParticleGenerator::SEMI_EULER);
    rainGen->custom(Particle::ParticleShape::Sphere, Vector4(0.5f, 0.7f, 1.0f, 0.7f), 0.25f);
    rainGen->setLimits(Vector3D(-100.0f, 20.0f, -100.0f),Vector3D(200.0f, 200.0f, 200.0f));
    rain->addForce(gravity);
}

void SceneFinal::update(double dt) {
    spawnTimer += dt; shootTimer += dt;
    if (spawnTimer >= nextSpawn) {
        spawnTimer = 0.0f;
        nextSpawn = randomInterval(spawnIntervalMin, spawnIntervalMax);
        spawnTarget(randomInterval(0.0f, 2.0f) < 1.0f);//para elegir si se envia por la izquierda o por la derecha
    }
    checkHits();
    rotateFrisbees(dt);
    sparks->update(dt);
    rain->update(dt);
}

void SceneFinal::cleanup() {
    delete gun;
    gun = nullptr;
    if (gEscenaP5.getSystem()) {
        gEscenaP5.getSystem()->clear();
    }
    system = nullptr;

    delete sparks;
    sparks = nullptr;
    delete gravity;
    gravity = nullptr;
    water->release();
    water = nullptr;
    delete rain;
    rain = nullptr;
    rainGen = nullptr;
}

void SceneFinal::keyPress(unsigned char key, const physx::PxTransform& camera) {
    Vector3D pos = camera.p;
    Vector3D dir = Vector3D(camera.q.rotate(physx::PxVec3(0.0f, 0.0f, -1.0f)));
    switch (key) {
        case 'v':
        {
            vientoActivo = !vientoActivo;
            system->activarViento(vientoActivo, Vector3(23.3428f, 0.0f, 0.0f));
            break;
        }
    }
}

void SceneFinal::handleMouseCallback(float x, float y, const physx::PxTransform& cameraTransform) {
    if (shootTimer >= shootCooldown) {
        shootTimer = 0.0f;
        gun->shoot(x, y, cameraTransform);
        system->getSolidos().back()->comprobarDinamico()->setName("bullet");
    }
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

    //Invocacion
    SolidoRigido* obs = SistemaSolidoRigido::crearCajaDinamica(gEscenaP5.getPhysics(), gEscenaP5.getScene(), PxTransform(start, PxQuat(PxIdentity)),
        obsFrisbeeSize, obsDensity, Vector4(1.0f, 0.3f, 0.0f, 1.0f), obsLifeTime);

    obs->comprobarDinamico()->setLinearVelocity(velocity);
    obs->comprobarDinamico()->setName("frisbee");
    system->agregar(obs);
    system->activarFlotar(obs);
}

void SceneFinal::rotateFrisbees(float dt) {
    for (auto* solid : system->getSolidos()) {
        PxRigidDynamic* body = solid->comprobarDinamico();
        if (string(body->getName()) == "frisbee") {
            float angulo = (frisbeeSpinSpeed * dt) / 2.0f;
            PxQuat quat(0 * sin(angulo), 1 * sin(angulo), 0 * sin(angulo), cos(angulo));

            PxTransform tr = body->getGlobalPose();
            tr.q = (tr.q * quat).getNormalized(); //quaterniobn interior para rotarlo.
            body->setGlobalPose(tr);
        }
    }
}

void SceneFinal::checkHits() {
    for (auto* solid : system->getSolidos()) {
        PxRigidDynamic* body = solid->comprobarDinamico();

        if (body->userData) {  //LAS COSAS LLAMADAS HIT NO SE COMPRUEBAN, POR LO QUE NO LES PASARÁ NADA SI VUELVEN A CHOCAR CON COSAS
            std::string name = body->getName();
            if (name == "bullet") { //BALA: Ha chocado, puntua y se aparta
                explode(body->getGlobalPose().p);
                body->setName("hit");
                body->setGlobalPose(PxTransform(PxVec3(0.0f, -100.0f, 0.0f)));
            }
            else if (name == "frisbee") { //FRISBEE se anota como golpeado y por tanto deja de puntuar
                if (body->getGlobalPose().p.y <= 29.0f){  //eS QUE Si no en el agua por la flotacion acababan golpeandose frisbees entre si
                    body->setActorFlag(PxActorFlag::eDISABLE_SIMULATION, true);
                }
                else {
                    score++;
                    display_text = "Puntos: " + std::to_string(score);

                }
                solid->getRenderItem()->color = Vector4(0.5f, 0.5f, 0.5f, 1.0f);
                body->setName("hit");
            }
        }
    }
}

void SceneFinal::explode(PxVec3 position) {
    sparkGen->setPosition(Vector3D(position));
    for (int i = 0; i < 20; i++) {
        sparkGen->spawnParticle();
    }
}