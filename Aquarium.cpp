#include "Aquarium.h"

#include "Milieu.h"
#include <limits>


Aquarium::Aquarium( int width, int height, int _delay ) : CImgDisplay(), delay( _delay )
{

   int         screenWidth = 1280; //screen_width();
   int         screenHeight = 1024; //screen_height();


   cout << "const Aquarium" << endl;

   flotte = new Milieu( width, height );
   assign( *flotte, "Simulation d'ecosysteme" );

   move( static_cast<int>((screenWidth-width)/2), static_cast<int>((screenHeight-height)/2) );

}


Aquarium::~Aquarium( void )
{

   delete flotte;

   cout << "dest Aquarium" << endl;

}

void Aquarium::run(void)
{
    cout << "running Aquarium" << endl;

    while (!is_closed())
    {
        if (is_key())
        {
            int touche = key();

            if (is_keyESC())
            {
                close();
            }
            else if (touche == 'm' || touche == 'M' ||
                     touche == 'c' || touche == 'C' ||
                     touche == 'p' || touche == 'P')
            {
                int id;

                cout << "\nIdentifiant de la Bestiole : ";

                if (!(cin >> id))
                {
                    cout << "Identifiant invalide." << endl;
                    cin.clear();
                    cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
                }
                else
                {
                    cin.ignore(std::numeric_limits<streamsize>::max(), '\n');

                    if (touche == 'm' || touche == 'M')
                    {
                        if (flotte->tuerBestiole(id))
                            cout << "Bestiole marquee comme morte." << endl;
                        else
                            cout << "Bestiole introuvable." << endl;
                    }

                    else if (touche == 'c' || touche == 'C')
                    {
                        if (flotte->clonerBestiole(id))
                            cout << "Bestiole clonee." << endl;
                        else
                            cout << "Bestiole introuvable ou deja morte." << endl;
                    }

                    else if (touche == 'p' || touche == 'P')
                    {
                        int choix;

                        cout << "\nChoisir une personnalite :" << endl;
                        cout << "1 - Gregaire" << endl;
                        cout << "2 - Peureuse" << endl;
                        cout << "3 - Kamikaze" << endl;
                        cout << "4 - Prevoyante" << endl;
                        cout << "5 - Multiple" << endl;
                        cout << "Votre choix : ";

                        if (!(cin >> choix))
                        {
                            cout << "Choix invalide." << endl;
                            cin.clear();
                            cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
                        }
                        else
                        {
                            cin.ignore(std::numeric_limits<streamsize>::max(), '\n');

                            TypeComportement type;
                            bool choixValide = true;

                            switch (choix)
                            {
                                case 1:
                                    type = TypeComportement::GREGAIRE;
                                    break;

                                case 2:
                                    type = TypeComportement::PEUREUSE;
                                    break;

                                case 3:
                                    type = TypeComportement::KAMIKAZE;
                                    break;

                                case 4:
                                    type = TypeComportement::PREVOYANTE;
                                    break;

                                case 5:
                                    type = TypeComportement::MULTIPLE;
                                    break;

                                default:
                                    choixValide = false;
                                    cout << "Personnalite invalide." << endl;
                            }

                            if (choixValide)
                            {
                                if (flotte->changerPersonnalite(id, type))
                                    cout << "Personnalite modifiee." << endl;
                                else
                                    cout << "Bestiole introuvable ou deja morte." << endl;
                            }
                        }
                    }
                }
            }
        }

        flotte->step();
        display(*flotte);

        wait(delay);
    }
}