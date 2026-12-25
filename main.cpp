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
int nrMaxMateri, nrMaxNote=21, raspuns;
char verity, materie[30];
struct Materie
{
    char mat[30];
    int ore;
    int note[21];
}v[21];
void logare()
{
    cout<<"Bine ati venit!\nVa rugam sa introduceti numarul de materii\n(fara purtare)\n";
    cin>>nrMaxMateri;
    cout<<"Introduceti pe rand numele materiei ce virgula intre ele\n";
    if(cin.peek()=='\n')
        cin.ignore();
    char materie[256];
    cin.getline(materie, 256);
    char* x=strtok(materie, ",;:");
    int i=0;
    while(i<nrMaxMateri && x!=nullptr)
    {
        while(*x==' ')
            x++;
        strcpy(v[i].mat, x);
        i++;
        x=strtok(nullptr, ",;:");
    }
    strcpy(v[nrMaxMateri].mat, "Pur");
    cout<<"Introduceti pe rand numarul de ore pe saptamana la fiecare materie\n";
    for(int i=0;i<nrMaxMateri;i++)
        cin>>v[i].ore;
    v[nrMaxMateri].ore=2;
    nrMaxMateri++;
    fin.close();
    ofstream fout("backup.txt");
    fout<<"1\n"<<nrMaxMateri<<"\n";
    for(int i=0;i<nrMaxMateri;i++)
        fout<<v[i].mat<<" "<<v[i].ore<<"\n"<<"0 \n";
    fout.close();
    fin.close();
    fin.open("date.txt");
    cout<<"Materile au fost salvate in fisier\nAcum va puteti introduce notele\nVa multumim!\n\n";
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
            logare();
            citire();
        }
        refaDate=true;
    }
    fin>>nrMaxMateri;
    for(int i=0;i<nrMaxMateri;i++)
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
        fout<<verity<<"\n"<<nrMaxMateri<<"\n";
        for(int i=0;i<nrMaxMateri;i++)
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
    fout<<verity<<"\n"<<nrMaxMateri<<"\n";
    for(int i=0;i<nrMaxMateri;i++)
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
    for(int i=0;i<nrMaxMateri;i++)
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
    for(int i=0;i<nrMaxNote;i++)
        if(arr[i]!=0)
            s+=arr[i];
        else
            return round(s/i*100)/100;
}
int nrNote(int arr[])
{
    int C=0;
    for(int i=0;i<nrMaxNote;i++)
        if(arr[i]!=0)
            C++;
        else
            return C;
}
void mediaGenerala()
{
    int m[22];
    for(int i=0;i<nrMaxMateri;i++)
    {
        m[i]=round(medie(v[i].note));
        if(v[i].note[0]==0)
            m[i]=10;
    }
    m[nrMaxMateri]=0;
    cout<<medie(m)<<"\n";
}
void afisareMedii()
{
    for(int i=0;i<nrMaxMateri;i++)
    {
        cout<<"Media "<<v[i].mat<<": ";
        if(v[i].note[0]!=0)
        {
            cout<<medie(v[i].note);
            if(v[i].ore+3<=nrNote(v[i].note))
                cout<<" Medie incheiata";
        }
        else
            cout<<"-";
        if(medie(v[i].note)<5)
            cout<<" Ai grija sa rezolvi asta!";
        cout<<"\n";
    }
    cout<<"Media generala: ";
    mediaGenerala();
    cout<<"\n";
}
void marireaMediei(Materie arr[21])
{
    cout<<"Nume materie: ";
    cin>>materie;
    for(int i=0;i<nrMaxMateri;i++)
        if(!strcmp(materie, arr[i].mat))
        {
            cout<<"Media dorita: ";
            float n;
            cin>>n;
            int a[21], C;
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
}
void notaMax(Materie arr[21])
{
    cout<<"Nume materie: ";
    cin>>materie;
    for(int i=0;i<nrMaxMateri;i++)
        if(!strcmp(materie, arr[i].mat))
        {
            int b[21];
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
    fout<<"1\n"<<nrMaxMateri<<"\n";
    for(int i=0;i<nrMaxMateri;i++)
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
                    cout<<"Nota a fost adaugata\n! Fisierul trebuie updatat !\n\n";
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
                    cout<<"Ultima nota a fost stearsa\n! Fisierul trebuie updatat !\n\n";
                }break;
                case 3:
                {
                    char note[45];
                    cout<<"Notele: ";
                    if(cin.peek()=='\n')
                        cin.ignore();
                    cin.getline(note, 45);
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
                    cout<<"Notele au fost modificate\n! Fisierul trebuie updatat !\n\n";
                }break;
                default:cout<<"eroare: valoare gresita introdusa\n\n";break;
            }
        }
    fout.close();
    fin.open("date.txt");
}
int main()
{
    cout<<"Catalog Digital v1.0.0\nFacut de Sergiu\n\n";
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
            case 6:golireFisier("date.txt");cout<<"Toate datele corupte au fost sterse\nInchidere terminal\n";this_thread::sleep_for(chrono::seconds(3));return 0;
            case 7:backup();cout<<"Back-up creat\n\n";break;
            case 8:golireFisier("date.txt");golireFisier("backup.txt");cout<<"resetare\n";this_thread::sleep_for(chrono::seconds(3));cout<<"Inchidere terminal\n";this_thread::sleep_for(chrono::seconds(2));return 0;
            default:cout<<"eroare: valoare gresita introdusa\n\n";break;
        }
    }
}
