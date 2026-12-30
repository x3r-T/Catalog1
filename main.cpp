#include <iostream>
#include <cstring>
#include <cmath>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>
#include <limits>
using namespace std;
ifstream fin("date.txt");
int nrMaterii, raspuns;
const int nrMaxMaterii=103, nrMaxNote=20;
char verity, materie[4], daNu;
struct Materie
{
    char mat[4];
    int ore;
    int note[nrMaxNote];
}v[nrMaxMaterii];
void signing()
{// Daca apare problema la toate cout-urile, ignora
    cout<<"Bine ai venit!\nTe rog sa selectezi materiile (va dura mult, fi foarte atent):\n";
    struct {
        char cod[4];
        const char* nume;
    }listaMaterii[nrMaxMaterii-1]={
        {"ROM", "Romana"},
        {"LAT", "Latina"},
        {"ENG", "Engleza"},
        {"FRN", "Franceza"},
        {"GER", "Germana"},
        {"ESP", "Spaniola"},
        {"ITA", "Italiana"},
        {"RUS", "Rusa"},
        {"MAG", "Maghiara"},
        {"JPN", "Japoneza"},
        {"CHN", "Chineza"},
        {"TRK", "Turca"},
        {"LUS", "Literatura universala / studii culturale"},
        {"MAT", "Matematica (inclusiv extinsa / aplicata)"},
        {"INF", "Informatica"},
        {"TIC", "Tehnologia informatiei si comunicatiilor"},
        {"FIZ", "Fizica"},
        {"CHI", "Chimie"},
        {"BIO", "Biologie"},
        {"ECL", "Ecologie / Protectia mediului"},
        {"IST", "Istorie (inclusiv universala / tematica)"},
        {"HOL", "Istoria evreilor / Holocaustului"},
        {"MIN", "Istoria minoritatilor"},
        {"GEO", "Geografie"},
        {"LOG", "Logica, argumentare si comunicare"},
        {"PSI", "Psihologie"},
        {"SOC", "Sociologie"},
        {"EDC", "Educatie civica / Studii sociale"},
        {"EDS", "Ed. sociala"},
        {"FIL", "Filosofie"},
        {"EDP", "Ed. plastica / Desen"},
        {"EDM", "Ed. muzicala / Muzica"},
        {"EDF", "Ed. fizica / Sport"},
        {"EDT", "Ed. tehnologica si aplicatii practice (ETAP)"},
        {"EDA", "Ed. antreprenoriala"},
        {"ECO", "Economie / Economie aplicata"},
        {"CTB", "Contabilitate"},
        {"FIN", "Finante"},
        {"MKT", "Marketing"},
        {"MNG", "Management / Management hotelier"},
        {"LGC", "Legislatie comerciala"},
        {"TCM", "Tehnici comerciale / Merceologie"},
        {"TPC", "Tehnologia preparatelor culinare"},
        {"AIG", "Anatomie, igiena si tehnici de ingrijire corporala"},
        {"MEC", "Mecanica"},
        {"MCN", "Materiale de constructii"},
        {"DTC", "Desen tehnic / CAD"},
        {"ELT", "Electrotehnica"},
        {"ELA", "Electronica si automatizari"},
        {"ENR", "Energetica"},
        {"TRN", "Transporturi"},
        {"TLC", "Telecomunicatii"},
        {"PMD", "Productie media"},
        {"TPL", "Tehnici poligrafice"},
        {"SLV", "Silvicultura"},
        {"AGR", "Agricultura"},
        {"HRT", "Horticultura"},
        {"INA", "Industrie alimentara"},
        {"PDL", "Pedologie"},
        {"PRM", "Controlul calitatii"},
        {"IPR", "Instruire practica / Practica de specialitate"},
        {"INS", "Instrument principal / Canto"},
        {"TSD", "Teorie-solfegiu-dicteu"},
        {"ARM", "Armonie"},
        {"IMU", "Istoria muzicii"},
        {"ACI", "Ansamblu coral / instrumental"},
        {"PCT", "Pictura"},
        {"SCP", "Sculptura"},
        {"GRF", "Grafica"},
        {"DGN", "Design"},
        {"IAR", "Istoria artelor"},
        {"STF", "Studiul formei"},
        {"PAR", "Proiectare de arhitectura"},
        {"PRS", "Perspectiva / Reprezentari"},
        {"TIR", "Tehnici de investigare si restaurare / Chimie aplicata restaurarii"},
        {"DCL", "Dans clasic / Dans contemporan"},
        {"RPR", "Repertoriu"},
        {"AAD", "Anatomie aplicata dansului"},
        {"AAC", "Arta actorului"},
        {"VRS", "Vorbire scenica / Miscare scenica"},
        {"IMP", "Improvizatie"},
        {"ITH", "Istoria teatrului"},
        {"PSE", "Psihologie educationala"},
        {"PDG", "Pedagogie"},
        {"DDS", "Didactica de specialitate / Metodici"},
        {"ELC", "Elemente de comunicare"},
        {"PRP", "Practica pedagogica"},
        {"TMS", "Teorie si metodica sportiva"},
        {"PGS", "Pregatire sportiva (ramura de sport)"},
        {"AFE", "Anatomie / Fiziologia efortului"},
        {"BMC", "Biomecanica"},
        {"ARB", "Arbitraj / Regulamente sportive"},
        {"REL", "Religie"},
        {"DGM", "Dogmatica"},
        {"MRL", "Morala"},
        {"ISB", "Istorie bisericeasca"},
        {"LTG", "Liturgica"},
        {"LBL", "Limbi biblice / liturgice"},
        {"INM", "Instructie militara"},
        {"RGM", "Regulamente militare"},
        {"EFM", "Educatie fizica militara"},
        {"OPT", "Optional"}
    };
    nrMaterii=0;
    this_thread::sleep_for(chrono::seconds(2));
    for(int i=0;i<nrMaxMaterii-1;i++)
    {
        cout<<listaMaterii[i].cod<<"-"<<listaMaterii[i].nume<<"[Y/n] ";
        cin>>daNu;
        if(tolower(daNu)=='y')
        {
            strcpy(v[nrMaterii].mat, listaMaterii[i].cod);
            cout<<"Numarul de ore pe saptamana: ";
            cin>>v[nrMaterii].ore;
            v[nrMaterii].note[0]=0;
            nrMaterii++;
            for(int i=0;i<5;i++) {cout<<".";this_thread::sleep_for(chrono::milliseconds(200));}
            cout<<"\n";
        }
    }
    cout<<"PUR-Purtare\n";
    strcpy(v[nrMaterii].mat, "PUR");
    v[nrMaterii].ore=2;
    v[nrMaterii].note[0]=0;
    nrMaterii++;
    fin.close();
    ofstream fout("backup.txt");
    fout<<"1\n"<<nrMaterii<<"\n";
    for(int i=0;i<nrMaterii;i++)
        fout<<v[i].mat<<" "<<v[i].ore<<"\n"<<"0 \n";
    fout.close();
    fin.open("date.txt");
    for(int i=0;i<5;i++) {cout<<".";this_thread::sleep_for(chrono::milliseconds(500));}
    cout<<"\nMaterile au fost salvate in fisier\n";
    for(int i=0;i<5;i++) {cout<<".";this_thread::sleep_for(chrono::milliseconds(500));}
    cout<<"\nBackup a fost facut\n";
    this_thread::sleep_for(chrono::seconds(2));
    cout<<"Acum poti introduce notele\nMultumesc!\n\n";
    this_thread::sleep_for(chrono::seconds(2));
}
void citire()
{
    bool refaDate=false;
    fin>>verity;
    if(verity!='1')
    {
        fin.close();
        fin.open("backup.txt");
        fin>>verity;
        if(verity!='1')
        {
            signing();
            citire();
        }
        refaDate=true;
    }
    fin>>nrMaterii;
    for(int i=0;i<nrMaterii;i++)
    {
        fin>>v[i].mat>>v[i].ore;
        for(int j=0;j<nrMaxNote;j++)
        {
            fin>>v[i].note[j];
            if(v[i].note[j]==0)
                break;
        }
    }
    if(refaDate)
    {
        ofstream fout("date.txt");
        fout<<verity<<"\n"<<nrMaterii<<"\n";
        for(int i=0;i<nrMaterii;i++)
        {
            fout<<v[i].mat<<" "<<v[i].ore<<"\n";
            for(int j=0;j<nrMaxNote;j++)
            {
                fout<<v[i].note[j]<<" ";
                if(v[i].note[j]==0)
                    break;
            }
            fout<<"\n";
        }
    }
}
void backup()
{
    ofstream fout("backup.txt");
    fout<<verity<<"\n"<<nrMaterii<<"\n";
    for(int i=0;i<nrMaterii;i++)
    {
        fout<<v[i].mat<<" "<<v[i].ore<<"\n";
        for(int j=0;j<nrMaxNote;j++)
        {
            fout<<v[i].note[j]<<" ";
            if(v[i].note[j]==0)
                break;
        }
        fout<<"\n";
    }
    fout.close();
}
void golireFisier(const char fisier[])
{
    fin.close();
    ofstream fout(fisier);
    fout<<"";
    fout.close();
}
void afisareNote()
{
    for(int i=0;i<nrMaterii;i++)
    {
        cout<<v[i].mat<<": ";
        for(int j=0;j<nrMaxNote;j++)
        {
            if(v[i].note[j]!=0)
                cout<<v[i].note[j]<<" ";
            if(v[i].note[0]==0)
            {
                cout<<"-";
                break;
            }
        }
        cout<<"\n";
    }
    cout<<"\n";
}
float medie(int arr[])
{
    float s=0;
    int i;
    for(i=0;i<nrMaxNote;i++)
        if(arr[i]!=0)
            s+=arr[i];
        else
            break;
    return round(s/i*100)/100;
}
int nrNote(int arr[])
{
    int C=0;
    for(int i=0;i<nrMaxNote;i++)
        if(arr[i]!=0)
            C++;
        else
            break;
    return C;
}
void mediaGenerala()
{
    int m[nrMaxMaterii+1];
    for(int i=0;i<nrMaterii;i++)
    {
        m[i]=round(medie(v[i].note));
        if(v[i].note[0]==0)
            m[i]=10;
    }
    m[nrMaterii]=0;
    cout<<medie(m)<<"\n";
}
void afisareMedii()
{
    for(int i=0;i<nrMaterii;i++)
    {
        cout<<"Media "<<v[i].mat<<": ";
        if(v[i].note[0]!=0)
        {
            cout<<medie(v[i].note);
            if(v[i].ore+3<=nrNote(v[i].note))
                cout<<" (Medie incheiata)";
        }
        else
            cout<<"-";
        if(medie(v[i].note)<5)
            cout<<" (Ai grija sa rezolvi asta!)";
        cout<<"\n";
    }
    cout<<"Media generala: ";
    mediaGenerala();
    cout<<"\n";
}
void marireaMediei(Materie arr[])
{
    cout<<"Nume materie: ";
    cin>>materie;
    for(int i=0;i<4;i++)
        materie[i]=toupper(materie[i]);
    bool gasit=false;
    for(int i=0;i<nrMaterii;i++)
        if(!strcmp(materie, arr[i].mat))
        {
            gasit=true;
            cout<<"Media dorita: ";
            float n;
            cin>>n;
            if(n<1 || n>10)
            {
                cout<<"eroare: valoare gresita introdusa\n\n";
                marireaMediei(v);
                break;
            }
            int a[nrMaxMaterii], C;
            for(int j=0;j<nrMaxNote;j++)
                a[j]=v[i].note[j];
            int b=nrNote(a);
            while(round(medie(a))<=round(n) && b<nrMaxNote)
            {
                C=0;
                while(C<=10)
                {
                    a[b]=C;
                    a[b+1]=0;
                    if(round(medie(a))<round(n))
                        C++;
                    else
                        break;
                }
                b++;
            }
            cout<<"Mai ai nevoie de notele: ";
            for(int j=nrNote(v[i].note);j<b;j++)
                if(a[j]!=0)
                    cout<<a[j]<<" ";
            cout<<"\n\n";
        }
    if(!gasit)
    {
        cout<<"eroare: materia nu exista\n\n";
        marireaMediei(v);
    }
}
void notaMax(Materie arr[])
{
    cout<<"Nume materie: ";
    cin>>materie;
    for(int i=0;i<4;i++)
        materie[i]=toupper(materie[i]);
    bool gasit=false;
    for(int i=0;i<nrMaterii;i++)
        if(!strcmp(materie, arr[i].mat))
        {
            gasit=true;
            int b[nrMaxMaterii];
            for(int j=0;j<nrMaxNote;j++)
                b[j]=arr[i].note[j];
            int aux=nrNote(b), C=1;
            while(C<=10)
            {
                b[aux]=C;
                b[aux+1]=0;
                if(round(medie(b))<round(medie(arr[i].note)))
                    C++;
                else
                {
                    cout<<"Trebuie sa iei cel putin: "<<C<<"\n\n";
                    break;
                }
            }
        }
    if(!gasit)
    {
        cout<<"eroare: materia nu exista\n\n";
        notaMax(v);
    }
}
void modificareNote()
{
    cout<<"1. Adauga o nota\n";
    cout<<"2. Sterge o nota\n";
    cout<<"3. Schimba toate notele\n";
    cin>>raspuns;
    fin.close();
    ofstream fout("date.txt");
    cout<<"Materia: ";
    cin>>materie;
    for(int i=0;i<4;i++)
        materie[i]=toupper(materie[i]);
    bool gasit=false;
    fout<<"1\n"<<nrMaterii<<"\n";
    for(int i=0;i<nrMaterii;i++)
        if(strcmp(materie, v[i].mat)!=0)
        {
            fout<<v[i].mat<<" "<<v[i].ore<<"\n";
            for(int j=0;j<nrMaxNote;j++)
            {
                fout<<v[i].note[j]<<" ";
                if(v[i].note[j]==0)
                    break;
            }
            fout<<"\n";
        }
        else
        {
            gasit=true;
            fout<<v[i].mat<<" "<<v[i].ore<<"\n";
            switch(raspuns)
            {
                case 1:
                {
                    cout<<"Nota: ";
                    for(int j=0;j<nrMaxNote-1;j++)
                        if(v[i].note[j]==0)
                        {
                            cin>>v[i].note[j];
                            if(v[i].note[j]<1 || v[i].note[j]>10)
                            {
                                cout<<"Nota nu poate fi aleasa\n";
                                v[i].note[j]=0;
                                fout<<v[i].note[j]<<" ";
                                break;
                            }
                            v[i].note[j+1]=0;
                            fout<<v[i].note[j]<<" "<<v[i].note[j+1]<<" ";
                            break;
                        }
                        else
                            fout<<v[i].note[j]<<" ";
                    fout<<"\n";
                    cout<<"Nota a fost adaugata\n\n";
                }break;
                case 2:
                {
                    for(int j=1;j<nrMaxNote;j++)
                        if(v[i].note[j]==0)
                        {
                            v[i].note[j-1]=0;
                            fout<<"0 ";
                            break;
                        }
                        else
                            fout<<v[i].note[j]<<" ";
                    fout<<"\n";
                    cout<<"Ultima nota a fost stearsa\n\n";
                }break;
                case 3:
                {
                    char note[60];
                    cout<<"Notele: ";
                    if(cin.peek()=='\n')
                        cin.ignore();
                    cin.getline(note, 60);
                    stringstream ss(note);
                    int x, j=0;
                    while(ss>>x && j<nrMaxNote-1)
                    {
                        v[i].note[j]=x;
                        j++;
                        if(x<1 || x>10)
                        {
                            cout<<"Nota invalida\n";
                            j--;
                        }
                    }
                    v[i].note[j]=0;
                    for(int k=0;k<=j;k++)
                    {
                        if(v[i].note[k]==0)
                            break;
                        fout<<v[i].note[k]<<" ";
                    }
                    fout<<"0 \n";
                    cout<<"Notele au fost modificate\n\n";
                }break;
                default:cout<<"eroare: valoare gresita introdusa\n\n";modificareNote();break;
            }
        }
    if(!gasit)
    {
        cout<<"eroare: materia nu exista\n\n";
        modificareNote();
    }
    fout.close();
    fin.open("date.txt");
}
int main()
{
    cout<<"Catalog Digital v1.1.2\nFacut de xerty\n\n";
    this_thread::sleep_for(chrono::seconds(1));
    citire();
    while(true)
    {
        cout<<"0. Opreste\n";
        cout<<"1. Note\n";
        cout<<"2. Medii\n";
        cout<<"3. Marirea mediei\n";
        cout<<"4. Nota minima pentru a nu schimba media\n";
        cout<<"5. Modifica notele\n";
        cout<<"6. Stergere datelor corupte\n";
        cout<<"7. Creeaza backup\n";
        cout<<"8. Stergerea tuturor datelor\n";
        cin>>raspuns;
        switch(raspuns)
        {
            case 0:cout<<"Inchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            case 1:afisareNote();break;
            case 2:afisareMedii();break;
            case 3:marireaMediei(v);break;
            case 4:notaMax(v);break;
            case 5:modificareNote();break;
            case 6:golireFisier("date.txt");cout<<"stergere ";for(int i=0;i<5;i++) {cout<<".";this_thread::sleep_for(chrono::seconds(1));}cout<<"\nToate datele corupte au fost sterse\n";this_thread::sleep_for(chrono::seconds(1));cout<<"Inchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            case 7:backup();cout<<"Backup creat\n\n";break;
            case 8:golireFisier("date.txt");golireFisier("backup.txt");cout<<"resetare ";for(int i=0;i<5;i++) {cout<<".";this_thread::sleep_for(chrono::seconds(1));}cout<<"\nInchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            default:cout<<"eroare: valoare gresita introdusa\n\n";break;
        }
    }
}
