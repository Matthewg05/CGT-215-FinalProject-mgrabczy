#include <iostream>
#include <cmath>
#include <vector>
#include <random>
//imported nuget packages
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <SFML/Audio.hpp>

//imported namspaces
using namespace std;
using namespace sf;
using namespace sfp;

//objects that are drawn with sprites will rotate and collide around their center
void DrawCentered(RenderWindow& window, PhysicsSprite& object) {
    Sprite image = object;
    FloatRect bounds = image.getLocalBounds();
    image.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    image.setPosition(object.getCenter());
    window.draw(image);
}

//objects that go off screen will apear on the opposite side with the same velocity and direction
void WrapAround(PhysicsSprite& object, float WIDTH, float HEIGHT) {
    Vector2f pos = object.getCenter();
    if (pos.x > WIDTH + object.getSize().x / 2.0f) {
        pos.x = 0 - object.getSize().x / 2.0f;
    }
	else if (pos.x < 0 - object.getSize().x / 2.0f) {
		pos.x = WIDTH + object.getSize().x / 2.0f;
	}
    else if (pos.y > HEIGHT + object.getSize().y / 2.0f) {
        pos.y = 0 - object.getSize().y / 2.0f;
    }
    else if (pos.y < 0 - object.getSize().y / 2.0f) {
        pos.y = HEIGHT + object.getSize().y / 2.0f;
    }
    object.setCenter(pos);
}

//makes it easier to position text for the HUD
Vector2f GetTextSize(Text text) {
    FloatRect r = text.getGlobalBounds();
    return Vector2f(r.width, r.height);
}
//main loop
int main() {


    //size of the window
    const float WIDTH = 800.0f;
    const float HEIGHT = 600.0f;

    //pi value is used to help calculate rotation for the physics sprites
    const float PI = 3.14159265358979323846f;

    //creates the window for the game
    RenderWindow window(VideoMode(WIDTH, HEIGHT), "Asteroids");
    //sets a steady framerate to avoid lag
    window.setFramerateLimit(60);
   


    //loads the sound effect and music files
    SoundBuffer phaserBuffer, explosionBuffer, fire1Buffer, fire2Buffer, fire3Buffer, fire4Buffer,
        torpedoesreadyBuffer, torpedoesready2Buffer, torpedoesready3Buffer, torpedoFireBuffer, hit1Buffer, hit2Buffer, hit3Buffer,
        hit4Buffer, hit5Buffer, hit6Buffer, hit7Buffer, hit8Buffer, gameoverBuffer,
        khanA1Buffer, khanA2Buffer, khanA3Buffer, khanA4Buffer, khanA5Buffer, khanA6Buffer,
        khanB1Buffer, khanB2Buffer, khanB3Buffer, khanB4Buffer, khanB5Buffer, khanB6Buffer, khanB7Buffer, khanThemeBuffer;
    if (!phaserBuffer.loadFromFile("sounds/phaser(final).ogg") ||
        !explosionBuffer.loadFromFile("sounds/explosion.ogg") ||
        !fire1Buffer.loadFromFile("sounds/fire_1.ogg") ||
        !fire2Buffer.loadFromFile("sounds/fire_2.ogg") ||
        !fire3Buffer.loadFromFile("sounds/fire_3.ogg") ||
        !fire4Buffer.loadFromFile("sounds/fire_4.ogg") ||
        !torpedoesreadyBuffer.loadFromFile("sounds/torpedoes_ready.ogg") ||
        !torpedoesready2Buffer.loadFromFile("sounds/torpedoes_ready_2.ogg") ||
        !torpedoesready3Buffer.loadFromFile("sounds/torpedoes_ready_3.ogg") ||
        !torpedoFireBuffer.loadFromFile("sounds/torpedo_launch.ogg") ||
        !hit1Buffer.loadFromFile("sounds/hit_1.ogg") ||
        !hit2Buffer.loadFromFile("sounds/hit_2.ogg") ||
        !hit3Buffer.loadFromFile("sounds/hit_3.ogg") ||
        !hit4Buffer.loadFromFile("sounds/hit_4.ogg") ||
        !hit5Buffer.loadFromFile("sounds/hit_5.ogg") ||
        !hit6Buffer.loadFromFile("sounds/hit_6.ogg") ||
        !hit7Buffer.loadFromFile("sounds/hit_7.ogg") ||
        !hit8Buffer.loadFromFile("sounds/hit_8.ogg") ||
        !khanA1Buffer.loadFromFile("sounds/khan_arrive_1.ogg") ||
        !khanA2Buffer.loadFromFile("sounds/khan_arrive_2.ogg") ||
        !khanA3Buffer.loadFromFile("sounds/khan_arrive_3.ogg") ||
        !khanA4Buffer.loadFromFile("sounds/khan_arrive_4.ogg") ||
        !khanA5Buffer.loadFromFile("sounds/khan_arrive_5.ogg") ||
        !khanA6Buffer.loadFromFile("sounds/khan_arrive_6.ogg") ||
        !khanB1Buffer.loadFromFile("sounds/khan_hit_1.ogg") ||
        !khanB2Buffer.loadFromFile("sounds/khan_hit_2.ogg") ||
        !khanB3Buffer.loadFromFile("sounds/khan_hit_3.ogg") ||
        !khanB4Buffer.loadFromFile("sounds/khan_hit_4.ogg") ||
        !khanB5Buffer.loadFromFile("sounds/khan_hit_5.ogg") ||
        !khanB6Buffer.loadFromFile("sounds/khan_hit_6.ogg") ||
        !khanB7Buffer.loadFromFile("sounds/khan_hit_7.ogg") ||
        !gameoverBuffer.loadFromFile("sounds/game_over_music.ogg") ||
        !khanThemeBuffer.loadFromFile("sounds/khan_theme.ogg")) {
        cout << "could not load one or more sound files" << endl;
        return -1;
    }
    //allows the sound effects to be played without delay
    Sound phaserSound, explosion, fire1, fire2, fire3, fire4, torpedoesready, torpedoesready2, torpedoesready3, torpedoFire,
        hit1, hit2, hit3, hit4, hit5, hit6, hit7, hit8,
        khanA1, khanA2, khanA3, khanA4, khanA5, khanA6,
        khanB1, khanB2, khanB3, khanB4, khanB5, khanB6, khanB7, khanTheme,
        gameover;
    phaserSound.setBuffer(phaserBuffer);
    explosion.setBuffer(explosionBuffer);
    fire1.setBuffer(fire1Buffer);
    fire2.setBuffer(fire2Buffer);
    fire3.setBuffer(fire3Buffer);
    fire4.setBuffer(fire4Buffer);
    torpedoesready.setBuffer(torpedoesreadyBuffer);
    torpedoesready2.setBuffer(torpedoesready2Buffer);
    torpedoesready3.setBuffer(torpedoesready3Buffer);
    torpedoFire.setBuffer(torpedoFireBuffer);
    hit1.setBuffer(hit1Buffer);
    hit2.setBuffer(hit2Buffer);
    hit3.setBuffer(hit3Buffer);
    hit4.setBuffer(hit4Buffer);
    hit5.setBuffer(hit5Buffer);
    hit6.setBuffer(hit6Buffer);
    hit7.setBuffer(hit7Buffer);
    hit8.setBuffer(hit8Buffer);
    khanA1.setBuffer(khanA1Buffer);
    khanA2.setBuffer(khanA2Buffer);
    khanA3.setBuffer(khanA3Buffer);
    khanA4.setBuffer(khanA4Buffer);
    khanA5.setBuffer(khanA5Buffer);
    khanA6.setBuffer(khanA6Buffer);
    khanB1.setBuffer(khanB1Buffer);
    khanB2.setBuffer(khanB2Buffer);
    khanB3.setBuffer(khanB3Buffer);
    khanB4.setBuffer(khanB4Buffer);
    khanB5.setBuffer(khanB5Buffer);
    khanB6.setBuffer(khanB6Buffer);
    khanB7.setBuffer(khanB7Buffer);
    khanTheme.setBuffer(khanThemeBuffer);
    gameover.setBuffer(gameoverBuffer);

    //creates a vector for the multiple sound effects for launching torpedoes or getting hit
    std::vector<Sound> fireSounds = { fire1, fire2, fire3, fire4 };
    std::vector<Sound> hitSounds = { hit1, hit2, hit3, hit4, hit5, hit6, hit7, hit8 };
    std::vector<Sound> khanArriveSounds = { khanA1, khanA2, khanA3, khanA4, khanA5, khanA6 };
    std::vector<Sound> khanHitSounds = { khanB1, khanB2, khanB3, khanB4, khanB5, khanB6, khanB7 };
    std::vector<Sound> torpedoReadySounds = { torpedoesready, torpedoesready2, torpedoesready3 };

    //creates a random number generator to select 1 of the sound effects
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, 3);
    std::uniform_int_distribution<> hitDistrib(0, 7);
    std::uniform_int_distribution<> khanADistrib(0, 5);
    std::uniform_int_distribution<> khanBDistrib(0, 6);
    std::uniform_int_distribution<> torpedoDistrib(0, 2);

    // creates the distributions for the asteroids spawning in one of the 4 corners
    std::uniform_int_distribution<> cornerDistrib(0, 3);

    //loads the music for the game
    Music music;
    if (!music.openFromFile("sounds/music(final).ogg")) {
        cout << "Failed to load music(final).ogg ";
        return -1;
    }

    //creates contingencies for if the code can't find the textures
    Texture enterpriseTex, asteroidTex, phaserTex, bgTex, torpedoTex, r_phaserTex, reliantTex;
    if (!enterpriseTex.loadFromFile("images/enterprise(final).png") ||
        !asteroidTex.loadFromFile("images/asteroid(final).png") ||
        !phaserTex.loadFromFile("images/phaser(final).png") ||
        !bgTex.loadFromFile("images/background.png") ||
        !torpedoTex.loadFromFile("images/torpedo.png") ||
        !r_phaserTex.loadFromFile("images/r_phaser.png") ||
        !reliantTex.loadFromFile("images/reliant.png")) {
        std::cout << "Failed to load textures!" << std::endl;
        return -1;
    }
    //loads the font for the text
    Font fnt;
    if (!fnt.loadFromFile("Finalnew.ttf")) {
        cout << "Could not load font." << endl;
        exit(3);
    }
    //creates the background image
    Sprite background;
    background.setTexture(bgTex);

    while (window.isOpen()) {
        // plays, loops, and limits the volume for the music, and restarts the main music every time a new game begins
        gameover.stop();
        music.play();
        music.setLoop(true);
        music.setVolume(30);
        khanTheme.setVolume(50);
        torpedoesready2.setVolume(50);
        torpedoesready3.setVolume(50);
        phaserSound.setVolume(50);

        // creates a zero gravity environment
        World world(Vector2f(0, 0));

        //sets the initial values for the player elements
        int score(0);
        int health(100);
        int reliantHealth(100);
        int torpedoes(0);
        //sets the value for the torpedo inventory
        int torpedoesEarned = 0;
        //sets the boolian values to determine weather a torpedoes is launched or has hit an asteroid
        bool torpedoActive = false;
        bool torpedoHit = false;
        //boolenas for damaging the reliant
        bool reliantActive = false;
        bool reliantHitByAsteroid = false;
        bool reliantHitByPhaser = false;
        bool torpedoHitReliant = false;

        //creates the sprite for the enterprise and makes it's origin is the center rather than the top left corner
        PhysicsSprite enterprise;
        enterprise.setTexture(enterpriseTex);
        enterprise.setCenter(Vector2f((WIDTH / 2.0f), (HEIGHT / 2.0f)));
        world.AddPhysicsBody(enterprise);

        //creates the sprite and texture for the uss reliant(ufo)
        PhysicsSprite reliant;
        reliant.setTexture(reliantTex);
        reliant.setCenter(Vector2f((WIDTH / 2.0f), (HEIGHT / 2.0f)));
        std::uniform_real_distribution<float> ySpawnDistrib(60.0f, HEIGHT - 60.0f);
        //makeing it posible to for the reliant to spawn on either side of the screen
        std::uniform_int_distribution<> sideDistrib(0, 1);


        //creates the lists to allow for multiple phaser and asteroid sprites to be on screen
        PhysicsShapeList<PhysicsSprite> phasers;
        PhysicsShapeList<PhysicsSprite> asteroids;
        PhysicsShapeList<PhysicsSprite> reliantPhasers;

        //creates the torpedo sprite
        PhysicsSprite Torpedo;
        Torpedo.setTexture(torpedoTex);

        //sets the values for the game's timers 
        long phaserMS = 200;
        long torpedoMS = 2000;
        long asteroidMS = 0;
        long iFramesMS = 0;
        long reliantSpawnMS = 0;
        long reliantShootMS = 0;
        long reliantIFramesMS = 0;


        // sets the initial values for the enterprise's angle and velocity
        float enterpriseAngle = 0.0f;
        Vector2f enterpriseVelocity(0.0f, 0.0f);
        //constant values for the physics of the objects in-game
        const float ROTATION_SPEED = 200.0f;
        const float PHASER_SPEED = 1.0f;
        const float TORPEDO_SPEED = 0.5f;
        const float ACCELERATION = 0.01f;
        const float MAX_SPEED = 0.5f;
        const float FRICTION = 2.0f;
        const float RELIANT_SPEED = 0.2f;
        const float RELIANT_PHASER_SPEED = 0.3f;
        float reliantDirection = 1.0f;

        //integer values to determine collision between the phasers, asteroids, and the enterprise
        int hitPhaser = -1;
        int hitAsteroid = -1;
        int hitEnterprise = -1;
        //for when the reliant shoots the enterprise
        int hitReliantPhaser = -1;
        //for when the enterprise shoots the reliant
        int hitPlayerPhaserOnReliant = -1;
        //for phaser on phaser collision
        int enterprisePhaserHitByReliantPhaser = -1;
        int reliantPhaserHitByEnterprisePhaser = -1;
        //for reliant phaser and asteroid collision
        int hitReliantPhaserOnAsteroid = -1;
        int hitAsteroidByReliant = -1;
        //when Torpedo collides with reliant phaser
        int reliantPhaserHitByTorpedo = -1;


        //checks if the player has colided with an asteroid
        enterprise.onCollision = [&asteroids, &enterprise, &hitEnterprise, &reliantPhasers, &hitReliantPhaser](PhysicsBodyCollisionResult result) {
            if (result.object1 == enterprise || result.object2 == enterprise) {
                int a = 0;
                for (PhysicsSprite& asteroid : asteroids) {
                    if (result.object1 == asteroid || result.object2 == asteroid) {
                        hitEnterprise = a;
                        return;
                    }
                    a++;
                }

                int p = 0;
                for (PhysicsSprite& rPhaser : reliantPhasers) {
                    if (result.object1 == rPhaser || result.object2 == rPhaser) {
                        hitReliantPhaser = p;
                        return;
                    }
                    p++;
                }

            }
            };

        //checks if the reliant has been hit
        reliant.onCollision =
            [&asteroids, &phasers,
            &reliantHitByAsteroid,
            &hitPlayerPhaserOnReliant]
            (PhysicsBodyCollisionResult result) {

            // Checks if Reliant collided with an asteroid
            for (PhysicsSprite& asteroid : asteroids) {
                if (result.object1 == asteroid ||
                    result.object2 == asteroid) {

                    reliantHitByAsteroid = true;
                    return;
                }
            }

            // Checks if Reliant was hit by an Enterprise phaser
            if (hitPlayerPhaserOnReliant != -1)
                return;

            int p = 0;

            for (PhysicsSprite& shot : phasers) {

                if (result.object1 == shot ||
                    result.object2 == shot) {

                    hitPlayerPhaserOnReliant = p;
                    return;
                }

                p++;
            }
            };

        //creates a clock to keep track of the time between frames
        Clock clock;

        //the gameplay loop
        while (window.isOpen() && health > 0) {
            Time deltaTime = clock.restart();
            unsigned long deltaMS = deltaTime.asMilliseconds();
            phaserMS += deltaMS;
            torpedoMS += deltaMS;
            if (!reliantActive) {
                asteroidMS += deltaMS;
            }
            if (iFramesMS > 0) {
                iFramesMS -= deltaMS;
            }


            if (reliantIFramesMS > 0) {
                reliantIFramesMS -= deltaMS;
            }
            if (!reliantActive) {
                reliantSpawnMS += deltaMS;
            }
            else {
                reliantShootMS += deltaMS;
            }
            if (!reliantActive && reliantSpawnMS >= 20000) {
                reliantActive = true;
                reliantSpawnMS = 0;
                reliantHealth = 100;
                reliantShootMS = 0;



                int side = sideDistrib(gen);
                float yPos = ySpawnDistrib(gen);
                if (side == 0) {
                    // Reliant enters from the left
                    reliantDirection = 1.0f;

                    reliant.setCenter(Vector2f(
                        0 - reliant.getSize().x / 2.0f, yPos));

                    reliant.setVelocity(Vector2f(RELIANT_SPEED, 0.0f));

                    reliant.setRotation(90.0f);
                }
                else {
                    // Reliant enters from the right
                    reliantDirection = -1.0f;

                    reliant.setCenter(Vector2f(
                        WIDTH + reliant.getSize().x / 2.0f, yPos));

                    reliant.setVelocity(Vector2f(-RELIANT_SPEED, 0.0f));

                    reliant.setRotation(-90.0f);
                }
                //spawns reliant and plays his theme
                world.AddPhysicsBody(reliant);
                int randomIndex = khanADistrib(gen);
                khanArriveSounds[randomIndex].play();
                music.pause();
                khanTheme.play();
            }

            // Resume normal music after the Khan theme finishes
            if (khanTheme.getStatus() == Sound::Stopped &&
                music.getStatus() == Music::Paused) {

                music.play();
            }

            //make the reliant shoot where the player currently is
            if (reliantActive && reliantShootMS >= 2500) {
                reliantShootMS = 0;
                PhysicsSprite& r_phaser = reliantPhasers.Create();
                r_phaser.setTexture(r_phaserTex);
                //finds where the player is
                Vector2f toPlayer = enterprise.getCenter() - reliant.getCenter();
                float length = std::sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);
                Vector2f direction = (length > 0) ? (toPlayer / length) : Vector2f(0.0f, 1.0f);
                //sets angle and speed to be apropriate for the velicity to reaching the player
                float angle = std::atan2(direction.y, direction.x) * (180.0f / PI) + 90.0f;
                r_phaser.setCenter(reliant.getCenter() + direction * 50.0f);
                r_phaser.setRotation(angle);
                r_phaser.setVelocity(direction * RELIANT_PHASER_SPEED);

                //checks if the reliant's phasers hit the player, an asteroid, or a player's phaer or torpedo
                r_phaser.onCollision =
                    [&phasers, &asteroids, &reliantPhasers,
                    &enterprisePhaserHitByReliantPhaser,
                    &reliantPhaserHitByEnterprisePhaser, 
                    &hitReliantPhaserOnAsteroid, &hitAsteroidByReliant]
                    (PhysicsBodyCollisionResult result) {

                    if (enterprisePhaserHitByReliantPhaser == -1 &&
                        reliantPhaserHitByEnterprisePhaser == -1) {
                        int p = 0;
                        for (PhysicsSprite& shot : phasers) {
                            if (result.object1 == shot || result.object2 == shot) {
                                int r = 0;
                                for (PhysicsSprite& rPhaser : reliantPhasers) {
                                    if (result.object1 == rPhaser || result.object2 == rPhaser) {
                                        enterprisePhaserHitByReliantPhaser = p;
                                        reliantPhaserHitByEnterprisePhaser = r;
                                        return;
                                    }
                                    r++;
                                }
                            }
                            p++;
                        }
                    }

                    // checks if Reliant phaser hit an asteroid
                    if (hitReliantPhaserOnAsteroid != -1) return;

                    int a = 0;
                    for (PhysicsSprite& asteroid : asteroids) {
                        if (result.object1 == asteroid || result.object2 == asteroid) {
                            int r = 0;
                            for (PhysicsSprite& rPhaser : reliantPhasers) {
                                if (result.object1 == rPhaser || result.object2 == rPhaser) {
                                    hitReliantPhaserOnAsteroid = r;
                                    hitAsteroidByReliant = a;
                                    return;
                                }
                                r++;
                            }
                        }
                        a++;
                    }
                    };

                world.AddPhysicsBody(r_phaser);
                phaserSound.play();
            }

            // If the Enterprise was hit by a Reliant phaser
            if (hitReliantPhaser != -1) {
                int i = 0;
                for (PhysicsSprite& rPhaser : reliantPhasers) {
                    if (i == hitReliantPhaser) {
                        world.RemovePhysicsBody(rPhaser);
                        reliantPhasers.QueueRemove(rPhaser);
                        break;
                    }
                    i++;
                }
                
                world.UpdatePhysics(0, 1);
                reliantPhasers.DoRemovals();

                //the player will loose health and gain invincibility frames 
                if (iFramesMS <= 0) {
                    health -= 10;
                    iFramesMS = 3000;

                    if (health > 0) {
                        //player damage sound effect plays unless they are destroyed
                        int randomIndex = hitDistrib(gen);
                        hitSounds[randomIndex].play();
                    }
                }
                hitReliantPhaser = -1;
            }
            //code of the reliant taking damage
            if (reliantActive) {
                if (reliantHitByAsteroid) {
                    if (reliantIFramesMS <= 0) {
                        reliantHealth -= 10;
                        reliantIFramesMS = 2000;
                        int randomIndex = khanBDistrib(gen);
                        khanHitSounds[randomIndex].play();
                    }
                    reliantHitByAsteroid = false;
                }
                //if the reliant is destroyed, the player earns 100 points
                if (reliantHealth <= 0) {
                    world.RemovePhysicsBody(reliant);
                    reliantActive = false;
                    reliantSpawnMS = 0;
                    score += 100;

                }
                else {
                    //reliant will wrap around the screen like the player and asteroids
                    WrapAround(reliant, WIDTH, HEIGHT);
                }
            }

            if (hitReliantPhaser != -1) {
                int idx = 0;
                for (PhysicsSprite& shot : reliantPhasers) {
                    if (idx == hitReliantPhaser) {
                        world.RemovePhysicsBody(shot);
                        reliantPhasers.QueueRemove(shot);
                        break;
                    }
                    idx++;
                }
                hitReliantPhaser = -1;
            }

            for (PhysicsSprite& shot : reliantPhasers) {
                Vector2f pos = shot.getCenter();
                if (pos.x <0 || pos.x > WIDTH || pos.y < 0 || pos.y > HEIGHT) {
                    world.RemovePhysicsBody(shot);
                    reliantPhasers.QueueRemove(shot);
                }
            }
            reliantPhasers.DoRemovals();


            float dtSeconds = deltaTime.asSeconds();


            //sets up how to close the game
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }
            }
            //this creates a new asteroid every 4 seconds and sets it's initial position and velocity
            if (!reliantActive && asteroidMS >= 4000) {
                asteroidMS = 0;
                PhysicsSprite& asteroid = asteroids.Create();
                asteroid.setTexture(asteroidTex);
                int corner = cornerDistrib(gen);
                //this makes it so that each asteroid spawned has an equal chance of starting in one of the 4 corners
                switch (corner) {
                case 0:
                    asteroid.setCenter(Vector2f(0 - asteroid.getSize().x / 2.0f, 0 - asteroid.getSize().y / 2.0f));
                    asteroid.setVelocity(Vector2f(0.1f, 0.05f));
                    break;
                case 1:
                    asteroid.setCenter(Vector2f(WIDTH + asteroid.getSize().x / 2.0f, 0 - asteroid.getSize().y / 2.0f));
                    asteroid.setVelocity(Vector2f(-0.1f, 0.05f));
                    break;
                case 2:
                    asteroid.setCenter(Vector2f(0 - asteroid.getSize().x / 2.0f, HEIGHT + asteroid.getSize().y / 2.0f));
                    asteroid.setVelocity(Vector2f(0.1f, -0.05f));
                    break;
                case 3:
                    asteroid.setCenter(Vector2f(WIDTH + asteroid.getSize().x / 2.0f, HEIGHT + asteroid.getSize().y / 2.0f));
                    asteroid.setVelocity(Vector2f(-0.1f, -0.05f));
                    break;

                }

                world.AddPhysicsBody(asteroid);
            }

            //if the space bar is pressed, a new phaser sprite is created
            if (Keyboard::isKeyPressed(Keyboard::Space) && phaserMS >= 200) {
                phaserMS = 0;
                PhysicsSprite& phaser = phasers.Create();
                phaser.setTexture(phaserTex);

                //sets the angle of the phaser to be the same as the enterprise
                float rad = (enterpriseAngle - 90.0f) * (PI / 180.0f);
                Vector2f direction(std::cos(rad), std::sin(rad));
                //makes the phaser be infront of the enterprise
                phaser.setCenter(enterprise.getCenter() + direction * 50.0f);
                phaser.setRotation(enterpriseAngle);
                phaser.setVelocity(direction * PHASER_SPEED);

                // checking if a phaser sprite has collided with an asteroid or another phaser
                phaser.onCollision =
                    [&phasers, &asteroids, &hitPhaser, &hitAsteroid,
                    &reliantPhasers, &enterprisePhaserHitByReliantPhaser,
                    &reliantPhaserHitByEnterprisePhaser]
                    (PhysicsBodyCollisionResult result) {

                    //checks whether this collision was with a Reliant phaser
                    int r = 0;
                    for (PhysicsSprite& rPhaser : reliantPhasers) {
                        if (result.object1 == rPhaser || result.object2 == rPhaser) {
                            int p = 0;
                            for (PhysicsSprite& shot : phasers) {
                                if (result.object1 == shot || result.object2 == shot) {
                                    enterprisePhaserHitByReliantPhaser = p;
                                    reliantPhaserHitByEnterprisePhaser = r;
                                    return;
                                }
                                p++;
                            }
                        }
                        r++;
                    }

                    // Otherwise, keep the original asteroid collision check
                    if (hitPhaser != -1) return;
                    int a = 0;
                    for (PhysicsSprite& asteroid : asteroids) {
                        if (result.object2 == asteroid) {
                            int p = 0;
                            for (PhysicsSprite& shot : phasers) {
                                if (result.object1 == shot) {
                                    hitPhaser = p;
                                    hitAsteroid = a;
                                    return;
                                }
                                p++;
                            }
                        }
                        a++;
                    }
                    };
                //plays the phaser sound effect
                phaserSound.play();

                world.AddPhysicsBody(phaser);
            }

            // If a Reliant phaser hits an asteroid
            if (hitReliantPhaserOnAsteroid != -1) {
                int r = 0;
                for (PhysicsSprite& rPhaser : reliantPhasers) {
                    if (r == hitReliantPhaserOnAsteroid) {
                        world.RemovePhysicsBody(rPhaser);
                        reliantPhasers.QueueRemove(rPhaser);
                        explosion.play();
                        break;
                    }
                    r++;
                }

                int a = 0;
                for (PhysicsSprite& asteroid : asteroids) {
                    if (a == hitAsteroidByReliant) {
                        world.RemovePhysicsBody(asteroid);
                        asteroids.QueueRemove(asteroid);
                        break;
                    }
                    a++;
                }

                world.UpdatePhysics(0, 1);
                reliantPhasers.DoRemovals();
                asteroids.DoRemovals();

                hitReliantPhaserOnAsteroid = -1;
                hitAsteroidByReliant = -1;
            }


            // Fire torpedo with the shift key
            if (Keyboard::isKeyPressed(Keyboard::LShift) && torpedoes > 0 && !torpedoActive && torpedoMS >= 2000) {
                //subtracts 1 torpedo from the players "inventory"
                torpedoes--;
                torpedoMS = 0;
                //sets the direction to be the same as the enterprise
                float rad = (enterpriseAngle - 90.0f) * (PI / 180.0f);
                Vector2f direction(std::cos(rad), std::sin(rad));
                Torpedo.setCenter(enterprise.getCenter() + direction * 50.0f);
                Torpedo.setRotation(enterpriseAngle);
                Torpedo.setVelocity(direction * TORPEDO_SPEED);
                torpedoHit = false;
                //sets the previous boolian so that the torpedo is now drawn
                torpedoActive = true;

                //collision detection for the torpedo
                Torpedo.onCollision = [&torpedoHit, &torpedoHitReliant, &enterprise, &reliant, &reliantActive, &reliantPhasers, &reliantPhaserHitByTorpedo](PhysicsBodyCollisionResult result) {
                    // Ignores collision with the Enterprise 
                    if (result.object1 == enterprise || result.object2 == enterprise) {
                        return;
                    }
                    if (reliantActive && (result.object1 == reliant || result.object2 == reliant)) {
                        torpedoHitReliant = true;
                        return;
                    }
                    int r = 0;
                    for (PhysicsSprite& rPhaser : reliantPhasers) {
                        if (result.object1 == rPhaser || result.object2 == rPhaser) {
                            reliantPhaserHitByTorpedo = r;
                            return;
                        }
                        r++;
                    }
                    //sets the other boolian so that the torpedo and all asteroids are removed
                    torpedoHit = true;
                    };
                //causes 1 of the fire sound effects to play at random
                int randomIndex = distrib(gen);
                fireSounds[randomIndex].play();

                world.AddPhysicsBody(Torpedo);

            }


            if (deltaMS > 0) {
                world.UpdatePhysics(deltaMS);
                //removes reliant and enterprise phasers that colide with eachother
                if (enterprisePhaserHitByReliantPhaser != -1 &&
                    reliantPhaserHitByEnterprisePhaser != -1) {

                    int p = 0;

                    for (PhysicsSprite& shot : phasers) {
                        if (p == enterprisePhaserHitByReliantPhaser) {
                            world.RemovePhysicsBody(shot);
                            phasers.QueueRemove(shot);
                            break;
                        }
                        p++;
                    }

                    int r = 0;

                    for (PhysicsSprite& rPhaser : reliantPhasers) {
                        if (r == reliantPhaserHitByEnterprisePhaser) {
                            world.RemovePhysicsBody(rPhaser);
                            reliantPhasers.QueueRemove(rPhaser);
                            break;
                        }
                        r++;
                    }
                    world.UpdatePhysics(0, 1);
                    phasers.DoRemovals();
                    reliantPhasers.DoRemovals();

                    //reset the collision tracking
                    enterprisePhaserHitByReliantPhaser = -1;
                    reliantPhaserHitByEnterprisePhaser = -1;
                }


                //makes it so the reliant will keep its velocity after being hit
                if (reliantActive) {
                    reliant.setVelocity(Vector2f(
                        RELIANT_SPEED * reliantDirection,
                        0.0f
                    ));
                }

                //checks whether an Enterprise phaser hit the Reliant
                if (hitPlayerPhaserOnReliant != -1) {

                    int p = 0;

                    //finds and removes the phaser that hit
                    for (PhysicsSprite& shot : phasers) {

                        if (p == hitPlayerPhaserOnReliant) {

                            world.RemovePhysicsBody(shot);
                            phasers.QueueRemove(shot);

                            break;
                        }

                        p++;
                    }

                    //removes the projectile from the physics world
                    world.UpdatePhysics(0, 1);
                    phasers.DoRemovals();

                    //damages the Reliant
                    if (reliantActive && reliantIFramesMS <= 0) {
                        reliantHealth -= 10;

                        reliantIFramesMS = 2000;
                        //plays reliant damage sound
                        int randomIndex = khanBDistrib(gen);
                        khanHitSounds[randomIndex].play();
                    }

                    //resets the collision tracking
                    hitPlayerPhaserOnReliant = -1;
                }

                if (torpedoActive && reliantPhaserHitByTorpedo != -1) {
                    //removes the torpedo
                    world.RemovePhysicsBody(Torpedo);
                    torpedoActive = false;

                    //finds and removes the matching Reliant phaser
                    int r = 0;
                    for (PhysicsSprite& rPhaser : reliantPhasers) {
                        if (r == reliantPhaserHitByTorpedo) {
                            world.RemovePhysicsBody(rPhaser);
                            reliantPhasers.QueueRemove(rPhaser);
                            explosion.play();
                            break;
                        }
                        r++;
                    }

                    world.UpdatePhysics(0, 1);
                    reliantPhasers.DoRemovals();
                    reliantPhaserHitByTorpedo = -1;
                }

                //for hitting the reliant with a torpedo
                else if (torpedoActive && torpedoHitReliant) {
                world.RemovePhysicsBody(Torpedo);
                torpedoActive = false;
                torpedoHitReliant = false;
                //only 2 torpedoes are needed to take down the reliant
                if (reliantActive) {
                    reliantHealth -= 50;
                    reliantIFramesMS = 2000;
                    //damage sound effects
                    explosion.play();
                    int randomIndex = khanBDistrib(gen);
                    khanHitSounds[randomIndex].play();
                }
            }
                //when torpedo colides with an asteroid
                else if (torpedoActive && torpedoHit) {

                    //remove the torpedos
                    world.RemovePhysicsBody(Torpedo);
                    torpedoActive = false;

                    //removes every asteroid on screen
                    for (PhysicsSprite& asteroid : asteroids) {
                        world.RemovePhysicsBody(asteroid);
                        asteroids.QueueRemove(asteroid);
                    }

                    world.UpdatePhysics(0, 1);
                    asteroids.DoRemovals();

                    //torpedoHit boolian resets
                    torpedoHit = false;
                }
                //if a torpedo misses, it will despawn
                else if (torpedoActive && !torpedoHit) {
                    Vector2f pos = Torpedo.getCenter();
                    if (pos.x < 0 || pos.x > WIDTH ||
                        pos.y < 0 || pos.y > HEIGHT) {
                        world.RemovePhysicsBody(Torpedo);
                        torpedoActive = false;
                    }
                }
                //if a phaser hits an asteroid
                if (hitPhaser != -1) {
                    Vector2f hitPosition(0, 0);
                    bool wasBig = false;
                    bool wasSmall = false;

                    int i = 0;
                    for (PhysicsSprite& phaser : phasers) {
                        if (i == hitPhaser) {
                            world.RemovePhysicsBody(phaser);

                            phasers.QueueRemove(phaser);

                            explosion.play();
                            break;
                        }
                        i++;
                    }
                    i = 0;

                    for (PhysicsSprite& asteroid : asteroids) {
                        if (i == hitAsteroid) {
                            hitPosition = asteroid.getCenter();
                            //depending on the size of the asteroid that was shot, the new asteroid sizes are determined
                            wasBig = asteroid.getSize().x > 75.0f;
                            wasSmall = asteroid.getSize().x == 50.0f;

                            world.RemovePhysicsBody(asteroid);
                            asteroids.QueueRemove(asteroid);
                            //player score increases
                            score += 10;

                            int newMilestones = score / 100;
                            //another torpedo is added to the players "inventory" for every 100 points scored
                            if (newMilestones > torpedoesEarned) {
                                torpedoes += newMilestones - torpedoesEarned;
                                torpedoesEarned = newMilestones;
                                //one of the torpedo_ready_soundeffect will play to let the player know
                                int randomIndex = torpedoDistrib(gen);
                                torpedoReadySounds[randomIndex].play();
                            }

                            break;
                        }
                        i++;
                    }
                    world.UpdatePhysics(0, 1);
                    phasers.DoRemovals();
                    asteroids.DoRemovals();

                    //if a large asteroid was hit, with will split into 2 smaller asteroids
                    if (wasBig) {
                        PhysicsSprite& small1 = asteroids.Create();
                        small1.setTexture(asteroidTex);
                        small1.setSize(Vector2f(50, 50));
                        small1.setCenter(hitPosition + Vector2f(-30, 0));
                        small1.setVelocity(Vector2f(-0.15f, 0.1f));
                        world.AddPhysicsBody(small1);
                        PhysicsSprite& small2 = asteroids.Create();
                        small2.setTexture(asteroidTex);
                        small2.setSize(Vector2f(50, 50));
                        small2.setCenter(hitPosition + Vector2f(30, 0));
                        small2.setVelocity(Vector2f(0.15f, -0.1f));
                        world.AddPhysicsBody(small2);
                    }
                    //if it was a small asteroid, it will turn into 3 even smaller ones
                    if (wasSmall) {
                        PhysicsSprite& smaller1 = asteroids.Create();
                        smaller1.setTexture(asteroidTex);
                        smaller1.setSize(Vector2f(30, 30));
                        smaller1.setCenter(hitPosition + Vector2f(-15, 0));
                        smaller1.setVelocity(Vector2f(-0.2f, 0.15f));
                        world.AddPhysicsBody(smaller1);
                        PhysicsSprite& smaller2 = asteroids.Create();
                        smaller2.setTexture(asteroidTex);
                        smaller2.setSize(Vector2f(30, 30));
                        smaller2.setCenter(hitPosition + Vector2f(15, 0));
                        smaller2.setVelocity(Vector2f(0.2f, -0.15f));
                        world.AddPhysicsBody(smaller2);
                        PhysicsSprite& smaller3 = asteroids.Create();
                        smaller3.setTexture(asteroidTex);
                        smaller3.setSize(Vector2f(30, 30));
                        smaller3.setCenter(hitPosition + Vector2f(0, 15));
                        smaller3.setVelocity(Vector2f(-0.15f, -0.2f));
                        world.AddPhysicsBody(smaller3);
                       
                    }
                    //resets the collision detection integers
                    hitPhaser = -1;
                    hitAsteroid = -1;
                }
                //if player is hit, they lose health
                if (hitEnterprise != -1) {
                    if (iFramesMS <= 0) {
                        health -= 10;

                        iFramesMS = 3000;
                        if (health > 0) {
                            //damage sound effect only plays if there is health remaining
                            int randomIndex = hitDistrib(gen);
                            hitSounds[randomIndex].play();
                        }
                    }
                    //resets collision detection integer
                    hitEnterprise = -1;
                }

                //causes the asteroids to properly wrap around the screen
                for (PhysicsSprite& asteroid : asteroids) {
                    WrapAround(asteroid, WIDTH, HEIGHT);
                }

                //if phaser sprites go off screen, they are removed
                for (PhysicsSprite& phaser : phasers) {
                    Vector2f pos = phaser.getCenter();
                    if (pos.x < 0 || pos.x > WIDTH ||
                        pos.y < 0 || pos.y > HEIGHT) {
                        world.RemovePhysicsBody(phaser);
                        phasers.QueueRemove(phaser);
                    }
                }

                world.UpdatePhysics(0, 1);
                //the enterprise can wrap around the screen like the asteroids
                WrapAround(enterprise, WIDTH, HEIGHT);

                phasers.DoRemovals();

                //rotates the enterprise weather the player presses the left or right arrows
                if (Keyboard::isKeyPressed(Keyboard::Left)) {
                    enterpriseAngle -= ROTATION_SPEED * dtSeconds;
                }
                if (Keyboard::isKeyPressed(Keyboard::Right)) {
                    enterpriseAngle += ROTATION_SPEED * dtSeconds;
                }
                //tells weather the player is pressing the up or down arrow
                const bool movingForward = Keyboard::isKeyPressed(Keyboard::Up);
                const bool movingBackward = Keyboard::isKeyPressed(Keyboard::Down);
                //moves the enterprise forward at a pre determined acceleratio and speed
                if (movingForward) {
                    float rad = (enterpriseAngle - 90.0f) * (PI / 180.0f);
                    Vector2f direction(std::cos(rad), std::sin(rad));
                    enterpriseVelocity += direction * ACCELERATION;
                }
                //moves the enterprise backwards
                if (movingBackward) {
                    float rad = (enterpriseAngle - 90.0f) * (PI / 180.0f);
                    Vector2f direction(std::cos(rad), std::sin(rad));
                    enterpriseVelocity -= direction * ACCELERATION;
                }
                //makes it so that the enterprise slows down when no direction keys are pressed
                if (!movingForward && !movingBackward) {
                    const float drag = std::max(0.0f, 1.0f - FRICTION * dtSeconds);
                    enterpriseVelocity *= drag;
                }

                const float speed = std::sqrt(
                    enterpriseVelocity.x * enterpriseVelocity.x +
                    enterpriseVelocity.y * enterpriseVelocity.y);
                //makes it so that the enterpise can't go faster than a certain speed
                if (speed > MAX_SPEED) {
                    enterpriseVelocity *= MAX_SPEED / speed;
                }

                enterprise.setRotation(enterpriseAngle);
                enterprise.setVelocity(enterpriseVelocity);

            }

            // Always clear and display every frame
            window.clear(Color::Black);

            //draw background
            window.draw(background);

            //draw enterprise/player
            DrawCentered(window, enterprise);

            //draw phasers
            for (PhysicsSprite& phaser : phasers) {
                DrawCentered(window, phaser);
            }
            //draws enemy ship
            if (reliantActive) {
                DrawCentered(window, reliant);
            }
            //draws enemy ships phasers
            for (PhysicsSprite& r_phaser : reliantPhasers) {
                DrawCentered(window, r_phaser);
            }

            // Draw torpedo if it is currently active
            if (torpedoActive) {
                DrawCentered(window, Torpedo);
            }
            //draws asteroids
            for (PhysicsSprite& asteroid : asteroids) {
                DrawCentered(window, asteroid);
            }

            // draws the text for the score, health, and torpedos
            Text scoreText;
            scoreText.setString("Score: " + to_string(score));
            scoreText.setFont(fnt);
            scoreText.setPosition(Vector2f(760 - GetTextSize(scoreText).x, 10));
            window.draw(scoreText);

            Text healthText;
            healthText.setString("Health: " + to_string(health));
            healthText.setFont(fnt);
            healthText.setPosition(Vector2f(20, 10));
            window.draw(healthText);

            Text torpedoText;
            torpedoText.setString("Torpedoes: " + to_string(torpedoes));
            torpedoText.setFont(fnt);
            torpedoText.setPosition(Vector2f(20, 40));
            window.draw(torpedoText);

            window.display();
        }

        // Stops the normal music and plays the game over music
        music.stop();
        //if the reliant had just spawned and a game over was triggered, the khan theme will stop
        khanTheme.stop();
        gameover.play();

        // Set up Game Over text
        Text gameOverText;
        gameOverText.setString("GAME OVER");
        gameOverText.setFont(fnt);
        Vector2f sz = GetTextSize(gameOverText);
        gameOverText.setPosition(WIDTH / 2.0f - (sz.x / 2.0f), HEIGHT / 2.0f - (sz.y / 2.0f) - 30.0f);

        // Set up Restart instructions text
        Text restartText;
        restartText.setString("Press ENTER to Restart or ESC to Quit");
        restartText.setFont(fnt);
        restartText.setCharacterSize(20);
        Vector2f rSz = GetTextSize(restartText);
        restartText.setPosition(WIDTH / 2.0f - (rSz.x / 2.0f), HEIGHT / 2.0f + 20.0f);

        // Game Over loop
        bool restarting = false;
        while (window.isOpen() && !restarting) {
            Event event;
            while (window.pollEvent(event)) {
                // Close window if X is clicked or Escape is pressed
                if (event.type == Event::Closed ||
                    (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)) {
                    window.close();
                }

                // Restart if Enter is pressed (Event::KeyPressed ignores Spacebar completely)
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Return) {
                    restarting = true;
                }
            }

            // Render the Game Over screen cleanly every frame, asteroids and enterprise will disapear
            window.clear(Color::Black);
            window.draw(background);
            window.draw(gameOverText);
            window.draw(restartText);
            window.display();
        }

    } 
    return 0;
}
