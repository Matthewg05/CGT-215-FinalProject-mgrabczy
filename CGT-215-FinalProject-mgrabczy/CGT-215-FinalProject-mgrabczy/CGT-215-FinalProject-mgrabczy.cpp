#include <iostream>
#include <cmath>
//imported nuget packages
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <SFML/Audio.hpp>
#include <vector>
#include <random>

//imported namspaces
using namespace std;
using namespace sf;
using namespace sfp;

// objects that are drawn with sprites will rotate and collide around their center
void DrawCentered(RenderWindow& window, PhysicsSprite& object) {
    Sprite image = object;
    FloatRect bounds = image.getLocalBounds();
    image.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    image.setPosition(object.getCenter());
    window.draw(image);
}

//This causes objects that go off screen to apear on the opposite side with the same velocity and direction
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

    int main() {
        
 
// size of the window
    const float WIDTH = 800.0f;
    const float HEIGHT = 600.0f;

// pi value is used to help calculate rotation for the physics sprites
	const float PI = 3.14159265358979323846f;

    // creates the window for the game
    RenderWindow window(VideoMode(WIDTH, HEIGHT), "Asteroids");
    //sets a steady framerate to avoid lag
    window.setFramerateLimit(60);
    //creates a zero gravity environment
    World world(Vector2f(0, 0));

    //sets the initial values for the player elements
    int score(0);
    int health(100);
	int torpedoes(0);
    //sets the value for the torpedo inventory
    int torpedoesEarned = 0;  
    //sets the boolian values to determine weather a torpedoes is launched or has hit an asteroid
    bool torpedoActive = false;
    bool torpedoHit = false;

    
 

    //loads the sound effect and music files
    SoundBuffer phaserBuffer, fire1Buffer, fire2Buffer, fire3Buffer, torpedoesreadyBuffer, torpedoFireBuffer, hangonBuffer, gameoverBuffer;
    if (!phaserBuffer.loadFromFile("sounds/phaser_sound.ogg") ||
        !fire1Buffer.loadFromFile("sounds/fire_1.ogg") ||
		!fire2Buffer.loadFromFile("sounds/fire_2.ogg") ||
		!fire3Buffer.loadFromFile("sounds/fire_3.ogg") ||
        !torpedoesreadyBuffer.loadFromFile("sounds/torpedoes_ready.ogg") ||
        !torpedoFireBuffer.loadFromFile("sounds/torpedo_launch.ogg") ||
        !hangonBuffer.loadFromFile("sounds/hang_on.ogg") ||
        !gameoverBuffer.loadFromFile("sounds/game_over_music.ogg")) {
        cout << "could not load one or more sound files" << endl;
        return -1;
    }
    //allows the sound effects to be played without delay
    Sound phaserSound, fire1, fire2, fire3, torpedoesready, torpedoFire, hangon, gameover;
    phaserSound.setBuffer(phaserBuffer);
    fire1.setBuffer(fire1Buffer);
    fire2.setBuffer(fire2Buffer);
    fire3.setBuffer(fire3Buffer);
    torpedoesready.setBuffer(torpedoesreadyBuffer);
    torpedoFire.setBuffer(torpedoFireBuffer);
    hangon.setBuffer(hangonBuffer);
    gameover.setBuffer(gameoverBuffer);

    //creates a vector for the multiple sound effects for launching torpedoes
	std::vector<Sound> fireSounds = { fire1, fire2, fire3 };


    //creates a random number generator to select 1 of 3 sound effects
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, 2);

    //loads the music for the game
    Music music;
    if (!music.openFromFile("sounds/music_loop.ogg")) {
        cout << "Failed to load music_loop.ogg ";
        return -1;
    }
    //plays, loops, and limits the volume for the music
    music.play();
    music.setLoop(true);
	music.setVolume(50);

    //creates contingencies for if the code can't find the textures
    Texture enterpriseTex, asteroidTex, phaserTex, bgTex, torpedoTex;
    if (!enterpriseTex.loadFromFile("images/enterprise.png") ||
        !asteroidTex.loadFromFile("images/asteroid(big).png") ||
        !phaserTex.loadFromFile("images/phaser.png") ||
        !bgTex.loadFromFile("images/background.png") ||
        !torpedoTex.loadFromFile("images/torpedo.png")) {
        std::cout << "Failed to load textures!" << std::endl;
        return -1;
    }
    //loads the font for the text
    Font fnt;
    if (!fnt.loadFromFile("arial.ttf")) {
        cout << "Could not load font." << endl;
        exit(3);
    }
    //creates the background image
	Sprite background;
	background.setTexture(bgTex);
    
    //creates the sprite for the enterprise and makes it's origin is the center rather than the top left corner
    PhysicsSprite enterprise;
    enterprise.setTexture(enterpriseTex);
    enterprise.setCenter(Vector2f((WIDTH / 2.0f), (HEIGHT / 2.0f)));
    world.AddPhysicsBody(enterprise);


    //creates the lists to allow for multiple phaser and asteroid sprites to be on screen
    PhysicsShapeList<PhysicsSprite> phasers;
    PhysicsShapeList<PhysicsSprite> asteroids;

    //creates the torpedo sprite
	PhysicsSprite Torpedo;
	Torpedo.setTexture(torpedoTex);

    //sets the values for the game's timers 
    long phaserMS = 200;
	long asteroidMS = 0;
    long iFramesMS = 0;
    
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

	//integer values to determine collision between the phasers, asteroids, and the enterprise
	int hitPhaser = -1;
    int hitAsteroid = -1;
	int hitEnterprise = -1;

    //checks if the player has colided with an asteroid
    enterprise.onCollision = [&asteroids, &enterprise, &hitEnterprise](PhysicsBodyCollisionResult result) {
        if (result.object1 == enterprise || result.object2 == enterprise) {
            int a = 0;
            for (PhysicsSprite& asteroid : asteroids) {
                if (result.object1 == asteroid || result.object2 == asteroid) {
                    hitEnterprise = a;
                    return;
                }
                a++;
            }
        }
        };

	//creates a clock to keep track of the time between frames
    Clock clock;
   
    //the main game loop
   while (window.isOpen() && health > 0) {
        Time deltaTime = clock.restart();
        unsigned long deltaMS = deltaTime.asMilliseconds();
        phaserMS += deltaMS;
		asteroidMS += deltaMS;
        if (iFramesMS > 0) {
            iFramesMS -= deltaMS;
        }


        float dtSeconds = deltaTime.asSeconds();

       
        //sets up how to close the game
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
        }
		//this creates a new asteroid every 2 seconds and sets it's initial position and velocity
        if (asteroidMS >= 2000) {
            asteroidMS = 0;
                PhysicsSprite & asteroid = asteroids.Create();
            asteroid.setTexture(asteroidTex);
            asteroid.setCenter(Vector2f(0 - asteroid.getSize().x / 2.0f, 0 - asteroid.getSize().y / 2.0f));
            asteroid.setVelocity(Vector2f(0.1f, 0.05f));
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
            
            //this is the next step of checking if a phaser sprite has collided with an asteroid
            phaser.onCollision = [&phasers, &asteroids, &hitPhaser, &hitAsteroid]
            (PhysicsBodyCollisionResult result) {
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

        // Fire torpedo with the shift key
        if (Keyboard::isKeyPressed(Keyboard::LShift) && torpedoes > 0 && !torpedoActive) {
			//subtracts 1 torpedo from the players "inventory"
            torpedoes--;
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
            Torpedo.onCollision = [&torpedoHit, &enterprise](PhysicsBodyCollisionResult result) {
                // Ignores collision with the Enterprise 
                if (result.object1 == enterprise || result.object2 == enterprise) {
                    return;
                }
                //sets the other boolian so that the torpedo and all asteroids are removed
                torpedoHit = true;
                };
            //causes 1 of the 3 fire sound effeects to play at random
			int randomIndex = distrib(gen);
			fireSounds[randomIndex].play(); 
            
            world.AddPhysicsBody(Torpedo);

        }

        
        if (deltaMS > 0) {
            world.UpdatePhysics(deltaMS);

            // when torpedo colides with an asteroid
            if (torpedoActive && torpedoHit) {

                // Remove the torpedo 
                world.RemovePhysicsBody(Torpedo);
                torpedoActive = false;

                // Remove every asteroid on screen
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

                int i = 0;
                for (PhysicsSprite& phaser : phasers) {
                    if (i == hitPhaser) {
                        world.RemovePhysicsBody(phaser);
                        phasers.QueueRemove(phaser);
                        break;
                    }
                    i++;
                }
                i = 0;
                
                for (PhysicsSprite& asteroid : asteroids) {
                    if (i == hitAsteroid) {
                        hitPosition = asteroid.getCenter();
                        wasBig = asteroid.getSize().x > 75.0f;

                        world.RemovePhysicsBody(asteroid);
                        asteroids.QueueRemove(asteroid);
                        //player score increases
                        score += 10;

                        int newMilestones = score / 100;
						//another torpedo is added to the players "inventory" for every 100 points scored
                        if (newMilestones > torpedoesEarned) {
                            torpedoes += newMilestones - torpedoesEarned;
                            torpedoesEarned = newMilestones;
                            //torpedo_ready_soundeffect will play to let the player know
                            torpedoesready.play();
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
                    small1.setVelocity(Vector2f(- 0.15f, 0.1f));
                    world.AddPhysicsBody(small1);
                    PhysicsSprite& small2 = asteroids.Create();
                    small2.setTexture(asteroidTex);
                    small2.setSize(Vector2f(50, 50));
                    small2.setCenter(hitPosition + Vector2f(30, 0));
                    small2.setVelocity(Vector2f(0.15f, -0.1f));
                    world.AddPhysicsBody(small2);
                }

				//resets the collision detection integers
                hitPhaser = -1;
                hitAsteroid = -1;
            }
            //if player is hit, they lose health
            if (hitEnterprise != -1) {
                if (iFramesMS <= 0) {
                    health -= 10;
                    
                    iFramesMS = 1000;
					if (health > 0) {
                        //damage sound effect only plays if there is health remaining
                        hangon.play();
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
        scoreText.setString("Score: " +to_string(score));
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

     
     //Creates the game over screen and text
     window.display();
     Text gameOverText;
     gameOverText.setString("GAME OVER");
     gameOverText.setFont(fnt);
     Vector2f sz = GetTextSize(gameOverText);
     //makes the game over text appear in the center of the screen
     gameOverText.setPosition(400 - (sz.x / 2), 300 - (sz.y / 2));
     window.draw(gameOverText);
     window.display();
     //stops the normal music and plays the game over music
	 music.stop();
     gameover.play();

     while (true) {
         // if the space or enter key is pressed after the game is over, the window closes
         if (Keyboard::isKeyPressed(Keyboard::Enter) || Keyboard::isKeyPressed(Keyboard::Space)) {
             window.close();
             break;
         }
     }

}
