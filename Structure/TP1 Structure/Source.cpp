#include<iostream>
#include<fstream>
#include<string>
#include"DossierProfesseur.h"

using namespace std;

void fichierTransaction(string FD)
{
    DossierProfesseur* verifier;
    verifier = new DossierProfesseur("FT.txt");
     

    //Ouverture du fichier 
    ifstream fichier(FD);

    string alerte;
    // Lecture des informations du fichier FD
    while (fichier >> alerte)
    {
        cout << "Signe  : " << alerte << endl;
        //Lire chaque ligne du fichier
        //mode de recuperation d'information dans le bon format   
        if (alerte.find("-") != string::npos) {
            alerte = alerte.substr(1);
            cout <<"Le nom du prof donne est " << alerte << endl, (verifier)->supprimer(alerte); cout << endl;
        }
        else if (alerte == "#")
        {
            cout <<"Le professeur ayant le plus d'etudiant est :  " << (verifier)->afficherleprofplusetudiant() << endl;
            cout << endl;
        }     
        else if (alerte == "*")
        {
            cout <<"Le cour le plus demande est :  " << verifier->affichercoursplusdemande()<<endl;
            cout << endl;
        }
        else if (alerte.find("%") != string::npos)
        {
            alerte = alerte.substr(1);
            if (((verifier)->affichernbreprofpouruncours(alerte)) != 0)
            {
                int nb = (verifier)->affichernbreprofpouruncours(alerte);
                cout << "Le Nombre de professeur souhaitant enseigner le cours " << alerte <<" est : "<< (verifier)->affichernbreprofpouruncours(alerte) <<endl;
                cout << endl;
            }
            else
                cout <<"Le cours que vous avez entrer est introuvable" << endl;
            cout << endl;
        }
        else if (alerte == "$")
            verifier->recopier("FTMiseAjour.txt");
        else
            cout <<"Erreur " << alerte << " N'est pas autorise " << endl;
        cout << endl;
    }
    cout << endl;
    delete verifier;

}


int main()
{
    cout << " Nom et Prenom : KEITA SARAN MADY " << endl;
    cout << " Code Permanent : KEIS02060000" << endl;
    cout << "                " << endl;
    cout << " Nom et Prenom : BAH LAMARANA KADIATOU " << endl;
    cout << " Code Permanent : BAHK30629900 " << endl;
    cout << "                " << endl;

    fichierTransaction("FD.txt");
	return 0;
}