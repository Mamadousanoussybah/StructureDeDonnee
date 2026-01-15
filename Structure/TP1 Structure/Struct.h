#pragma once
using namespace std;
struct Cours
{
	string sigle;
	Cours* suivant;
};
struct Etudiant
{
	string nom;
	Etudiant* apres;
};


struct Professeur
{
	string nom;
	int ancien;
	Cours* listecours;
	Etudiant* listetudiants;
	Professeur* suivant;
};
