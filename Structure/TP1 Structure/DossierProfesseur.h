#ifndef Professeur_H
#define Professeur_H
#include<iostream>
#include<fstream>
#include"Struct.h"
#include<string>
using namespace std;

class DossierProfesseur
{
private:
	Professeur* head;
public:
	DossierProfesseur(string FT);
	~DossierProfesseur();
	void supprimer(string name);
	string afficherleprofplusetudiant();
	string affichercoursplusdemande();
	int affichernbreprofpouruncours(string coursdonne)const;
	void recopier(string FT);

};

#endif
