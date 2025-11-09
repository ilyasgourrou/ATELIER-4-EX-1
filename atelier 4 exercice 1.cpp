
/// EXERCICE 1 ATELIER 4 

#include <iostream>
#include <string>
#include <vector>
using namespace std;


  //=====Classe de base : Ressource ===
class Ressource {
protected:
    int id;
    string titre;
    string auteur;
    int annee;

public:
    Ressource(int id, string titre, string auteur, int annee)
        : id(id), titre(titre), auteur(auteur), annee(annee) {
    }

    virtual ~Ressource() {}

    // Méthodes virtuelles
    virtual void afficherInfos() const {
        cout << "ID: " << id << ", Titre: " << titre
            << ", Auteur: " << auteur << ", Annee: " << annee << endl;
    }

    virtual void telecharger() const {
        cout << "Telechargement de la ressource generique..." << endl;
    }

    // Surcharge du operateur 
    bool operator==(const Ressource& autre) const {
        return this->id == autre.id;
    }

    // Getters
    string getTitre() const { return titre; }
    string getAuteur() const { return auteur; }
    int getAnnee() const { return annee; }
};


  //== Classe Telechargeable

class Telechargeable {
public:
    virtual void telecharger() const {
        cout << "Telechargement via interface Telechargeable..." << endl;
    }

    void afficherMessage() const {
        cout << "Telechargement en cours..." << endl;
    }
};


  // Classe Livre

class Livre : public Ressource, public Telechargeable {
    int nubPages;

public:
    Livre(int id, string titre, string auteur, int annee, int nbPages)
        : Ressource(id, titre, auteur, annee), nubPages(nbPages) {
    }

    void afficherInfos() const override {
        cout << "[Livre] ";
        Ressource::afficherInfos();
        cout << "Nombre de pages : " << nubPages << endl;
    }

    void telecharger() const override {
        Telechargeable::afficherMessage();
        cout << "Telechargement du livre \"" << titre << "\" terminer." << endl;
    }
};


  // Classe Magazine

class Magazine : public Ressource, public Telechargeable {
    int numero;

public:
    Magazine(int id, string titre, string auteur, int annee, int numero)
        : Ressource(id, titre, auteur, annee), numero(numero) {
    }

    void afficherInfos() const override {
        cout << "Magazine ";
        Ressource::afficherInfos();
        cout << "Numero : " << numero << endl;
    }

    void telecharger() const override {
        Telechargeable::afficherMessage();
        cout << "Telechargement du magazine \"" << titre << "\" terminer." << endl;
    }
};


//   Classe Video

class Video : public Ressource, public Telechargeable {
    int duree; // en min

public:
    Video(int id, string titre, string auteur, int annee, int duree)
        : Ressource(id, titre, auteur, annee), duree(duree) {
    }

    void afficherInfos() const override {
        cout << "Video ";
        Ressource::afficherInfos();
        cout << "Duree : " << duree << " min" << endl;
    }

    void telecharger() const override {
        Telechargeable::afficherMessage();
        cout << "Telechargement de la video \"" << titre << "\" terminer." << endl;
    }
};


   //Classe Mediatheque

class Mediatheque {
    vector<Ressource*> ressources;

public:
    void ajouter(Ressource* r) {
        ressources.push_back(r);
    }

    void afficher() const {
        cout << "=== Contenu de la Mediatheque ===" << endl;
        for (auto r : ressources)
            r->afficherInfos();
    }

    // Rechercher par titre
    void rechercher(const string& titre) const {
        cout << "Recherche du titre \"" << titre << "\" :" << endl;
        for (auto r : ressources)
            if (r->getTitre() == titre)
                r->afficherInfos();
    }

    // Rechercher par annee
    void rechercher(int annee) const {
        cout << "Recherche par annee " << annee << " :" << endl;
        for (auto r : ressources)
            if (r->getAnnee() == annee)
                r->afficherInfos();
    }

    // Rechercher par auteur + annee
    void rechercher(const string& auteur, int annee) const {
        cout << "Recherche de l'auteur \"" << auteur << "\" en " << annee << " :" << endl;
        for (auto r : ressources)
            if (r->getAuteur() == auteur && r->getAnnee() == annee)
                r->afficherInfos();
    }
};


int main() {
    // Création de ressources
    Livre li1(1, "Mon Maroc", " Abdellah Taia ", 2022, 153);  // exemle de livre que deja vu
    Magazine m1(2, "Science & Vie", "Redaction S&V", 2024, 1234);  // exemle par internet
    Video v1(3, "Documentaire de ", "National Geographie", 2020, 60); // exemple virtule pour test le code

    // Test d'affichage 
    li1.afficherInfos();
    li1.telecharger();

    m1.afficherInfos();
    m1.telecharger();

    v1.afficherInfos();
    v1.telecharger();

    // Comparaison
    Livre l2(1, "Autre Livre", "Auteur X", 2020, 150);
    cout << "\nComparaison l1 et l2 : ";
    if (li1 == l2)
        cout << "Les deux ressources ont le même ID." << endl;
    else
        cout << "Les ressources sont différentes." << endl;

    // Gestion de la mediatheque
    Mediatheque med;
    med.ajouter(&li1);
    med.ajouter(&m1);
    med.ajouter(&v1);

    cout << endl;
    med.afficher();

    cout << endl;
    med.rechercher("Mon Maroc");
    med.rechercher(2020);
    med.rechercher("National Geographie", 2020);

    return 0;
}
