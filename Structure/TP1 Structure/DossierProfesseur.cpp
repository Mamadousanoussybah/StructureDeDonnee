#include "DossierProfesseur.h"
#include <cassert>
#include<string>
#include <list>
#include<iostream>
#include<fstream>
using namespace std;



DossierProfesseur::DossierProfesseur(string FT)
{ 
	// Ouverture du fichier 
	ifstream fichier(FT);

	string nom;
	int ancien;
	Professeur* derniere = nullptr;
	// Lire des informations depuis le fichier
	while (fichier >> nom >> ancien)
	{
		// Création d'un Professeur
		Professeur* nouveau = new Professeur();
		nouveau->nom = nom;
		nouveau->ancien = ancien;
		nouveau->suivant = nullptr;
		// Ajout d'un professeur à la liste chaînée
		if (head == nullptr)
			head = nouveau;
		else
			derniere->suivant = nouveau;
		derniere = nouveau;

		string sigle;
		Cours* derniere_cours = nullptr;
		// Lecture des cours de chaque professeur 
		while (fichier >> sigle && sigle != "&")
		{
			// Création d'un cour
			Cours* nouveau_cours = new Cours();
			nouveau_cours->sigle = sigle;
			nouveau_cours->suivant = nullptr;
			// Ajout d'un cour à la liste chaînée
			if (nouveau->listecours == nullptr)
			{
				nouveau->listecours = nouveau_cours;
			}	
			else
			{
				derniere_cours->suivant = nouveau_cours;
			}
				
			derniere_cours = nouveau_cours;
		}

		string nom_etudiant;
		Etudiant* derniere_etudiants = nullptr;
		// Lecture des etudiants de chaque professeur
		while (fichier >> nom_etudiant && nom_etudiant != "&")
		{
			// Création d'un etudiant
			Etudiant* nouveau_etudiants = new Etudiant();
			nouveau_etudiants->nom =nom_etudiant;
			nouveau_etudiants->apres = nullptr;
			// Ajout d'un etudiant à la liste chaînée
			if (nouveau->listetudiants == nullptr)
			{
				nouveau->listetudiants = nouveau_etudiants;
			}	
			else
			{
				derniere_etudiants->apres = nouveau_etudiants;
				
			}
			derniere_etudiants = nouveau_etudiants;
		}
	}

}

DossierProfesseur::~DossierProfesseur()
{

	// Destruction de la liste chainee
	// la destruction se fait de manière sequentielle
	Professeur* entete = head;

	while (entete != nullptr) {
		Etudiant* etudiant = entete->listetudiants;
		while (etudiant != nullptr) {
			Etudiant* etudiantSupprimer = etudiant;
			etudiant = etudiant->apres;
			delete etudiantSupprimer;
		}
		Cours* Cour = entete->listecours;
		while (Cour != nullptr) {
			Cours* CoursSupprimer = Cour;
			Cour = Cour->suivant;
			delete CoursSupprimer;
		}
		Professeur* professeurSupprimer = entete;
		entete = entete->suivant;
		delete professeurSupprimer;
	}
}

void DossierProfesseur::supprimer(string name)
{
	Professeur* P1 = head;
	Professeur* P2 = nullptr;
	bool test = false;

	while (P1 != nullptr)
	{
		if (P1->nom == name)
		{
			test = true;

			// Supprimer les étudiants liés à cet professeur
			Etudiant* etudiant = P1->listetudiants;
			while (etudiant != nullptr)
			{
				Etudiant* etudiantSupprimer = etudiant;
				etudiant = etudiant->apres;
				delete etudiantSupprimer;
			}

			// Supprimer les cours liés à ce professeur
			Cours* Cour = P1->listecours;
			while (Cour != nullptr)
			{
				Cours* CoursSupprimer = Cour;
				Cour = Cour->suivant;
				delete CoursSupprimer;
			}

			// Mettre à jour de la liste chaînée
			if (P2 == nullptr)
				head = P1->suivant;
			else
				P2->suivant = P1->suivant;

			Professeur* temp = P1;
			P1 = P1->suivant;
			delete temp;
		}
		else
		{
			P2 = P1;
			P1 = P1->suivant;
		}
	}

	//Il Affiche un message à l'utilisateur
	if (test)
		std::cout << "Professeurs supprimer avec succe." << std::endl;
	else
		std::cout << "Aucun professeur trouver avec le nom donnr." << std::endl;
}

string DossierProfesseur::afficherleprofplusetudiant()
{
	string nom;
	Professeur* entete = head;
	//Etudiants* dernier_etudiant;

	int compteur_etudiant;
	int nombre_Max_Etudiants = 0;  // Initialisation avec une valeur 0
	int nb1 = 0;
	int nb2 = 0;

	while (entete != nullptr) {
		compteur_etudiant = 0;
		Etudiant* dernier_etudiant = entete->listetudiants;
		nb1 = entete->ancien;

		while (dernier_etudiant != nullptr) 
		{
			compteur_etudiant++;
			dernier_etudiant = dernier_etudiant->apres;
		}
		if (nombre_Max_Etudiants == 0 || compteur_etudiant > nombre_Max_Etudiants || (compteur_etudiant == nombre_Max_Etudiants && nb1 > nb2))
		{
			nom = entete->nom;
			nombre_Max_Etudiants = compteur_etudiant;
			nb2 = nb1;
		}
		entete = entete->suivant;
	}

	return nom; // Sa retourne le nom du prof avec le plus d'étudiants
}

string DossierProfesseur::affichercoursplusdemande()
{

	Professeur* entete = head;
	int nb1 = 0;
	int nb2 = 0;

	// Initialisation des variables
	string coursPlusDemande;
	int nbre_Max_Prof = 0;
	int nbre_Prof = 0;

	// Parcours de la liste des professeurs
	while (entete != nullptr) {
		Cours* cour = entete->listecours;

		while (cour != nullptr) 
		{
			nb1 = entete->ancien;
			// Calcul du nombre de professeurs souhaitant enseigner le cours donné
			nbre_Prof = affichernbreprofpouruncours(cour->sigle);
			// Vérification du cours le plus demandé
			if (nbre_Max_Prof == 0)
			{
				nbre_Max_Prof = nbre_Prof;
				coursPlusDemande = cour->sigle;
				nb2 = entete->ancien;
			}
			else if (nbre_Prof > nbre_Max_Prof)
			{
				nbre_Max_Prof = nbre_Prof;
				coursPlusDemande = cour->sigle;
			}
			else if (nbre_Prof == nbre_Max_Prof)
			{
				if (nb1 > nb2)
				{
					nbre_Max_Prof = nbre_Prof;
					coursPlusDemande = cour->sigle;
					nb2 = nb1;
				}
				else
				{
					nbre_Max_Prof = nbre_Max_Prof;
					coursPlusDemande = coursPlusDemande;
					nb2= nb2;
				}

			}
			else
			{
				nbre_Max_Prof = nbre_Max_Prof;
				coursPlusDemande = coursPlusDemande;
			}

			cour = cour->suivant;
		}
		entete = entete->suivant;

	}
	return coursPlusDemande;
 
}

int DossierProfesseur::affichernbreprofpouruncours(string coursdonne) const
{
	Professeur* entete = head;
   

	int compteur = 0;
	bool valide = false;

	// Parcourt de la liste des profs
	while (entete != nullptr)
	{  
		Cours* dernier_cours = entete->listecours;
		dernier_cours = entete->listecours;
		// Parcourt de la liste des cours
		while (dernier_cours != nullptr)
		{
			//Compte le nombre de professeur 
			if (dernier_cours->sigle == coursdonne)
			{
				compteur++;
				valide = true;
			}
			dernier_cours = dernier_cours->suivant;
		}
		entete = entete->suivant;
	}
	// Condition de verification(verifier si la recherche du cour donné c'est bien passé ou non)
	// il retourne true si le nombre de professeur de l'operation c'est bien passé 
	// il retourne  false si l'operation  n'a pas été trouvé)
	if (valide)
		return true;
	else
		return false;

}

void DossierProfesseur::recopier(string FT)
{
	bool statut = true;

	// Ouverture du fichier en écriture
	ofstream fichier(FT, ios::out);
	if (!fichier.is_open()) 
	{
		cerr << "Erreur lors de l'ouverture du fichier " << FT << endl;
		return;
	}

	// Parcours de la liste chaînée de Professeur
	Professeur* prof = head;
	while (prof != nullptr) {
		// Écriture du nom et le prenom du prof dans le fichier
		fichier << prof->nom << endl << prof->ancien << endl;

		// Parcours de la liste chaînée des cours du Professeur
		Cours* cour_d = prof->listecours;
		while (cour_d != nullptr) {
			// Écriture du nom du cour dans le fichier Filename
			fichier << cour_d->sigle << endl;
			cour_d = cour_d->suivant;
		}

		// Écriture du caractère & pour séparer les cours d'avec les etudiants
		fichier << "&" << endl;

		// Parcours de la liste chaînée etudiants du professeur
		Etudiant* etud = prof->listetudiants;
		while (etud != nullptr) {
			// Écriture du nom de l'etudiant dans le fichier 
			fichier << etud->nom << endl;
			etud = etud->apres;

		}
		fichier << "&" << endl;

		prof = prof->suivant;
	}
	// Fermeture du fichier
	fichier.close();

	//Message pour l'utilisateur
	//La condition verifie si l'enregistrement c'est bien derouler
	if (statut)
		cout <<"Enregistrement effectue avec succes " << endl;
	else
		cout <<"Erreur lors de l'enregistrement" << endl;
}
