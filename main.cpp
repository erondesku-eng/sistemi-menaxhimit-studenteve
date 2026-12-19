
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Struktura per ruajtjen e te dhenave te studentit
struct Student {
    string emri;
    string mbiemri;
    int nrNotave;
    float notat[5];
};

// Lista e studenteve
Student studentet[100];
int nrStudenteve = 0;

// Funksioni per regjistrimin e studentit
void regjistroStudent() {
    if (nrStudenteve >= 100) {
        cout << "Nuk ka me vende per studente!\n";
        return;
    }

    cout << "Shkruaj emrin: ";
    getline(cin, studentet[nrStudenteve].emri);

    cout << "Shkruaj mbiemrin: ";
    getline(cin, studentet[nrStudenteve].mbiemri);

    cout << "Sa nota deshiron te regjistrosh (1-5): ";
    cin >> studentet[nrStudenteve].nrNotave;

    while (studentet[nrStudenteve].nrNotave < 1 ||
           studentet[nrStudenteve].nrNotave > 5) {
        cout << "Shkruaj nje numer nga 1 deri ne 5: ";
        cin >> studentet[nrStudenteve].nrNotave;
    }

    for (int i = 0; i < studentet[nrStudenteve].nrNotave; i++) {
        cout << "Nota " << i + 1 << ": ";
        cin >> studentet[nrStudenteve].notat[i];

        while (studentet[nrStudenteve].notat[i] < 5 ||
               studentet[nrStudenteve].notat[i] > 10) {
            cout << "Nota duhet te jete nga 5 deri ne 10: ";
            cin >> studentet[nrStudenteve].notat[i];
        }
    }

    nrStudenteve++;

    cout << "\nStudenti u regjistrua me sukses!\n";
}

// Funksioni per llogaritjen e mesatares
float llogaritMesataren(int indeksi) {
    float shuma = 0;

    for (int i = 0; i < studentet[indeksi].nrNotave; i++) {
        shuma += studentet[indeksi].notat[i];
    }

    return shuma / studentet[indeksi].nrNotave;
}

// Funksioni per shfaqjen e studenteve
void shfaqStudentet() {
    if (nrStudenteve == 0) {
        cout << "Nuk ka studente te regjistruar!\n";
        return;
    }

    for (int i = 0; i < nrStudenteve; i++) {
        cout << "\nStudenti: " << studentet[i].emri
             << " " << studentet[i].mbiemri << endl;

        cout << "Mesatarja: " << llogaritMesataren(i) << endl;
    }
}

// Funksioni per kontrollimin e suksesit
void kontrolloSuksesin() {
    int indeksi;

    if (nrStudenteve == 0) {
        cout << "Nuk ka studente te regjistruar!\n";
        return;
    }

    shfaqStudentet();

    cout << "\nZgjedh numrin e studentit (1-"
         << nrStudenteve << "): ";
    cin >> indeksi;

    if (indeksi < 1 || indeksi > nrStudenteve) {
        cout << "Zgjedhje e pavlefshme!\n";
        return;
    }

    float mesatarja = llogaritMesataren(indeksi - 1);

    if (mesatarja >= 6) {
        cout << "Studenti ka kaluar provimin!\n";
    } else {
        cout << "Studenti nuk ka kaluar provimin!\n";
    }
}

// Funksioni per kerkimin e studentit
void kerkoStudent() {
    string emri;
    bool uGjet = false;

    if (nrStudenteve == 0) {
        cout << "Nuk ka studente te regjistruar!\n";
        return;
    }

    cout << "Shkruaj emrin e studentit: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, emri);

    for (int i = 0; i < nrStudenteve; i++) {
        if (studentet[i].emri == emri) {
            cout << "Studenti u gjet: "
                 << studentet[i].emri << " "
                 << studentet[i].mbiemri << endl;

            uGjet = true;
        }
    }

    if (!uGjet) {
        cout << "Studenti nuk u gjet!\n";
    }
}

// Programi kryesor
int main() {
    int zgjedhja;

    do {
        cout << "\n===== SISTEMI PER MENAXHIMIN E STUDENTEVE =====\n";
        cout << "1. Regjistro studentin\n";
        cout << "2. Shfaq studentet\n";
        cout << "3. Llogarit mesataren\n";
        cout << "4. Kontrollo suksesin\n";
        cout << "5. Kerko studentin\n";
        cout << "0. Dil nga programi\n";

        cout << "\nZgjedh opsionin: ";
        cin >> zgjedhja;

        switch (zgjedhja) {
            case 1:
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                regjistroStudent();
                break;

            case 2:
                shfaqStudentet();
                break;

            case 3:
                if (nrStudenteve == 0) {
                    cout << "Nuk ka studente te regjistruar!\n";
                } else {
                    shfaqStudentet();
                }
                break;

            case 4:
                kontrolloSuksesin();
                break;

            case 5:
                kerkoStudent();
                break;

            case 0:
                cout << "Programi u mbyll me sukses!\n";
                break;

            default:
                cout << "Zgjedhje e gabuar! Provo perseri.\n";
        }

    } while (zgjedhja != 0);

    return 0;
}
