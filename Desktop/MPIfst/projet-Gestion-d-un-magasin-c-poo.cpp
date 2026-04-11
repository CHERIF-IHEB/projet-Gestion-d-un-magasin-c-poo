#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <algorithm> // pour sort, find_if
#include <cstdio>//pour l utilisation fichier(sauvgarder/charger)

using namespace std;

//Classe Produit
class Produit {
private:
    int idp;
    string np;
    string catp;
    float prix;
    int qstock;

public:
    // Constructeur avec valeurs par défaut
    Produit(int idpr=0, string npr="", string catpr="", float price=0.0, int qst=0) {
        idp = idpr;
        np = npr;
        catp = catpr;
        prix = price;
        qstock = qst;
    }

    // Constructeur de copie
    Produit(const Produit& A) {
        idp = A.idp;
        np = A.np;
        catp = A.catp;
        prix = A.prix;
        qstock = A.qstock;
    }

    // Getters
    int getId()const{ return idp; }
    string getNom()const{ return np; }
    string getCategorie()const{ return catp; }
    float getPrix()const{ return prix; }
    int getQstock()const{ return qstock; }
    // Setters ll qstock
    void setQstock(int q) { qstock = q; }
    //affichage
    void afficher() const {
        cout << "ID: " << idp<< " | Nom: " << np<< " | Catégorie: " << catp<< " | Prix: " << prix<< " | Quantité: " << qstock<< endl;
    }
};

//Conteneurs STL
vector<Produit> produits;
map<int, Produit> produitsParId;
set<string> categories;
list<Produit> produitsDisponibles;
list<Produit> produitssuprimes;
//Foncteurs simples
struct ComparerParNom {
    bool operator()(const Produit& p1, const Produit& p2) const {
        return p1.getNom() < p2.getNom();
    }
};

struct ComparerParPrix {
    bool operator()(const Produit& p1, const Produit& p2) const {
        return p1.getPrix() < p2.getPrix();
    }
};

struct EstDisponible {
    bool operator()(const Produit& p) const {
        return p.getQstock() > 0;
    }
};

// Ajouter un produit
void ajouterProduit() {
    int id, quantite;
    float prix;
    string nom, categorie;
    cout << "ID : "; cin >> id;
    cout << "Nom : "; cin >> nom;
    cout << "Categorie : "; cin >> categorie;
    cout << "Prix : "; cin >> prix;
    cout << "Quantite : "; cin >> quantite;
    Produit p(id, nom, categorie, prix, quantite);
    produits.push_back(p);
    // Mettre à jour map et set
    produitsParId[id] = p;
    categories.insert(categorie);//set<string> pas besoin de faire une condition 
    // Mettre à jour liste des produits disponibles
    if (EstDisponible()(p)) {
        produitsDisponibles.push_back(p);
    }

    cout << "Produit ajoute avec succes !" << endl;
}

// Rechercher un produit par ID
void rechercherProduitParId() {
    int idRecherche;
    cout << "Entrez l'ID du produit : ";
    cin >> idRecherche;
    // Recherche dans vector
    vector<Produit>::iterator it;
    for (it = produits.begin(); it != produits.end(); ++it) {
        if (it->getId() == idRecherche) {
            cout << "Produit trouve :\n";
            it->afficher();
            return;
        }
    }
    cout << "Produit introuvable.\n";
}
// Supprimer le dernier produit
void supprimerProduit() {
    if (!produits.empty()) {
        Produit p = produits.back();//vers dernier element
        produitsParId.erase(p.getId());//effacer son id dans map
        produits.pop_back();//supprimer dernier element(vector)
        cout << "Dernier produit supprime.\n";
	    produitssuprimes.push_back(p);//pour l affichage soit plus clair apres supression
    } else {
        cout << "Aucun produit a supprimer.\n";//rien a supprimer
    }
}
// Afficher tous les produits ll tri
void afficherProduits() {
	produitsDisponibles.clear();
    for (vector<Produit>::iterator it = produits.begin(); it != produits.end(); ++it) {
        it->afficher();
    }
}

// Afficher produits disponibles
void afficherDisponibles() {
	produitsDisponibles.clear();
    
    for (vector<Produit>::iterator it = produits.begin(); it != produits.end(); ++it) {
        if (EstDisponible()(*it)) {
            produitsDisponibles.push_back(*it);
        }
    }
    for (list<Produit>::iterator it = produitsDisponibles.begin(); it != produitsDisponibles.end(); ++it) {
        it->afficher();     
    }
    for (list<Produit>::iterator it =produitssuprimes.begin(); it != produitssuprimes.end(); ++it) {
    	cout<<"supprimé";
        it->afficher();     
    }   
}

// Trier par nom
void trierParNom() {
    sort(produits.begin(), produits.end(), ComparerParNom());
    cout << "Produits tries par nom.\n";
    afficherProduits(); //pour affichage après tri
}

// Trier par prix
void trierParPrix() {
    sort(produits.begin(), produits.end(), ComparerParPrix());
    cout << "Produits tries par prix.\n";
    afficherProduits(); //pour affichage après tri
}

//vendre produit
void vendreProduit() {
    int id;
    cin >> id;   // id du produit a vendre
    for (vector<Produit>::iterator it = produits.begin();it != produits.end(); ++it) {//parcours vector
        if (it->getId() == id) {
            if (it->getQstock() > 0) {// EstDisponible(on ne peut peut pas l utliliser directement puisque foncteur)
                it->setQstock(it->getQstock() - 1);
                cout << "Produit vendu.\n";
            } else {
                cout << "Produit non disponible.\n";
            }
            return;
        }
    }

    cout << "Produit introuvable.\n";
}
//reapprovisioner produit
void reapProduit() {
    int id;
    cin >> id;   // id du produit a reapprovisionner
    for (vector<Produit>::iterator it = produits.begin();it != produits.end(); ++it) {//parcours vector
        if (it->getId() == id) {
            it->setQstock(it->getQstock() + 1);
            cout << "Produit reapprovisionne.\n";
            return;
        }
    }

    cout << "Produit introuvable.\n";
}
//sauvgarder fl fichier
void sauvegarderProduits() {
    FILE* f = fopen("produits.txt", "w"); // écriture (vide le fichier)
    if (f == NULL) {
        cout << "Erreur ouverture fichier.\n";
        return;
    }

    for (vector<Produit>::iterator it = produits.begin(); it != produits.end(); ++it) {
        fprintf(f, "%d %s %s %.2f %d\n",
                it->getId(),
                it->getNom().c_str(),
                it->getCategorie().c_str(),
                it->getPrix(),
                it->getQstock());
    }

    fclose(f);
    cout << "Produits sauvegardes avec succes.\n";
}
//charger ml fichier
#include <cstdio>

void chargerProduits() {
    FILE* f = fopen("produits.txt", "r"); // lecture
    if (f == NULL) {
        cout << "Aucun fichier a charger.\n";
        return;
    }

    // vider les structures avant chargement
    produits.clear();
    produitsParId.clear();
    categories.clear();
    produitsDisponibles.clear();

    int id, qte;
    char nom[50], categorie[50];
    float prix;

    while (fscanf(f, "%d %s %s %f %d", &id, nom, categorie, &prix, &qte) != EOF) {
        Produit p(id, nom, categorie, prix, qte);

        produits.push_back(p);
        produitsParId[id] = p;
        categories.insert(categorie);

        if (qte > 0) {
            produitsDisponibles.push_back(p);
        }
    }

    fclose(f);
    cout << "Produits charges avec succes.\n";
}

//Main Menu
int main() {
    int choix;
    chargerProduits();
    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Ajouter un produit\n";
        cout << "2. Supprimer dernier produit\n";
        cout << "3. Trier produits par nom\n";
        cout << "4. Trier produits par prix\n";
        cout << "5. Rechercher un produit par ID\n";
        cout << "6. Afficher produits disponibles\n";
        cout << "7. vendre produit\n";
        cout << "8. reapprovisioner produit\n";
        cout << "0. Quitter\n";
        cout << "Votre choix : ";
        cin >> choix;

        switch (choix) {
            case 1: ajouterProduit(); break;
            case 2: supprimerProduit(); break;
            case 3: trierParNom(); break;
            case 4: trierParPrix(); break;
            case 5: rechercherProduitParId(); break;
            case 6: afficherDisponibles(); break;
            case 7: vendreProduit(); break;
            case 8: reapProduit(); break;
            case 0: cout << "Fin du programme.\n"; break;
            default: cout << "Choix invalide.\n";
        }

    } while (choix != 0);
    sauvegarderProduits();

    return 0;
}

