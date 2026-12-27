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
const int nrMaxMaterii=33, nrMaxNote=20;
char verity, materie[4], daNu;
struct Materie
{
    char mat[4];
    int ore;
    int note[nrMaxNote];
}v[nrMaxMaterii];
void signing()
{// Daca apare problema la toate cout-urile, ignora
    cout<<"Bine ai venit!\nTe rog sa selectezi materiile:\n";
    const char listaMaterii[nrMaxMaterii-1][4]={"ROM", "MAT", "CHI", "FIZ", "INF", "TIC", "IST", "BIO", "GEO", "EDS", "LOG", "PSI", "EDA", "ECO", "FIL", "ENG", "FRA", "GER", "ESP", "ITA", "RUS", "MAG", "UKR", "LAT", "ETP", "HOL", "MIN", "EDP", "EDM", "EDF", "REL", "OPT"};
    nrMaterii=0;
    for(int i=0;i<nrMaxMaterii-1;i++)
    {
        cout<<listaMaterii[i];
        switch(i)
        {
            case 0:cout<<"-Romana[Y/n] ";break;
            case 1:cout<<"-Matematica[Y/n] ";break;
            case 2:cout<<"-Chimie[Y/n] ";break;
            case 3:cout<<"-Fizica[Y/n] ";break;
            case 4:cout<<"-Informatica[Y/n] ";break;
            case 5:cout<<"-Tehnologia informatiei si comunicatiilor[Y/n] ";break;
            case 6:cout<<"-Istorie[Y/n] ";break;
            case 7:cout<<"-Biologie[Y/n] ";break;
            case 8:cout<<"-Geografie[Y/n] ";break;
            case 9:cout<<"-Ed. Sociala[Y/n] ";break;
            case 10:cout<<"-Logica[Y/n] ";break;
            case 11:cout<<"-Psihologie[Y/n] ";break;
            case 12:cout<<"-Ed. Antreprenoriala[Y/n] ";break;
            case 13:cout<<"-Economie[Y/n] ";break;
            case 14:cout<<"-Filosofie[Y/n] ";break;
            case 15:cout<<"-Engleza[Y/n] ";break;
            case 16:cout<<"-Franceza[Y/n] ";break;
            case 17:cout<<"-Germana[Y/n] ";break;
            case 18:cout<<"-Spaniola[Y/n] ";break;
            case 19:cout<<"-Italiana[Y/n] ";break;
            case 20:cout<<"-Rusa[Y/n] ";break;
            case 21:cout<<"-Maghiara[Y/n] ";break;
            case 22:cout<<"-Ucraineana[Y/n] ";break;
            case 23:cout<<"-Latina[Y/n] ";break;
            case 24:cout<<"-Ed. tehnologica si aplicatii practice (ETAP)[Y/n] ";break;
            case 25:cout<<"-Istoria evreilor/holocaustului[Y/n] ";break;
            case 26:cout<<"-Istoria minoritatilor[Y/n] ";break;
            case 27:cout<<"-Ed. plastica (Desen)[Y/n] ";break;
            case 28:cout<<"-Ed. muzicala (Muzica)[Y/n] ";break;
            case 29:cout<<"-Ed. fizica (Sport)[Y/n] ";break;
            case 30:cout<<"-Religie[Y/n] ";break;
            case 31:cout<<"-Optional[Y/n] ";break;
        }
        cin>>daNu;
        if(tolower(daNu)=='y')
        {
            strcpy(v[nrMaterii].mat, listaMaterii[i]);
            cout<<"Numarul de ore pe saptamana: ";
            cin>>v[nrMaterii].ore;
            v[nrMaterii].note[0]=0;
            nrMaterii++;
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
    fin.close();
    fin.open("date.txt");
    this_thread::sleep_for(chrono::seconds(2));
    cout<<"Materile au fost salvate in fisier\n";
    this_thread::sleep_for(chrono::seconds(2));
    cout<<"Back-up a fost facut\nAcum poti introduce notele\nMultumesc!\n\n";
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
    cout<<"Catalog Digital v1.1.1\nFacut de Sergiu\n\n";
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
        cout<<"6. Golire date corupte\n";
        cout<<"7. Creeaza backup\n";
        cout<<"8. Stergere date\n";
        cin>>raspuns;
        switch(raspuns)
        {
            case 0:cout<<"Inchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            case 1:afisareNote();break;
            case 2:afisareMedii();break;
            case 3:marireaMediei(v);break;
            case 4:notaMax(v);break;
            case 5:modificareNote();break;
            case 6:golireFisier("date.txt");cout<<"Toate datele corupte au fost sterse\n";this_thread::sleep_for(chrono::seconds(1));cout<<"Inchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            case 7:backup();cout<<"Back-up creat\n\n";break;
            case 8:golireFisier("date.txt");golireFisier("backup.txt");cout<<"resetare\n";this_thread::sleep_for(chrono::seconds(3));cout<<"Inchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            default:cout<<"eroare: valoare gresita introdusa\n\n";break;
        }
    }
}
