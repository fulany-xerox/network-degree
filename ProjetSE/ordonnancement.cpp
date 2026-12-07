#include "ordonnancement.h"

Ordonnancement::Ordonnancement(int id, int max, bool maRequisition, bool monArrivee)
{
    idOrdonnancement = id;

    criteres.requisition = maRequisition;
    criteres.arrivee = monArrivee;

    tempsMoyenSejour = 0;

    nombreProcessus = 0;
    nombreMax = max;
    tableauProcessus = new Processus*[nombreMax];
}



Ordonnancement::~Ordonnancement()
{

}







void Ordonnancement::ajouterProcessus(Processus* processus)
{
    if(nombreProcessus < nombreMax)
    {
        tableauProcessus[nombreProcessus] = processus;
        nombreProcessus++;
    }
}







void Ordonnancement::set_FIFO_sans_tempsMoyenSejour()
{
    tempsMoyenSejour = 0;
    tempMoyenAttente = 0;

    tabRecap.resize(nombreProcessus);

    int index, tmp, tmp2, tmp3;

    //vector<int> tempsArret(nombreProcessus), tempsSejour(nombreProcessus);

    //Creation et remplissage des tableaux tempsArrivee et tempsExecution
    vector <int> tempsExecution(nombreProcessus), tempsArrivee(nombreProcessus), idProcessus(nombreProcessus);
    for(int i = 0; i < nombreProcessus; i++)
    {
        tempsExecution[i] = tableauProcessus[i]->get_tempsExecution();
        tempsArrivee[i] = tableauProcessus[i]->get_tempsArrivee();
        idProcessus[i] = tableauProcessus[i]->get_idProcessus();
    }

    //Tri des tableaux tempsArrivee et tempsExecution
    if(!criteres.arrivee)
    {
        for (int i = 0; i < nombreProcessus; i++)
        {
            index = i;
            for (int j = i+1; j < nombreProcessus; j++)
            {
                if (tempsArrivee[index] > tempsArrivee[j])
                    index = j;
            }
            if (index != i)
            {
                tmp = tempsArrivee[i];
                tmp2 = tempsExecution[i];
                tmp3 = idProcessus[i];

                tempsArrivee[i] = tempsArrivee[index];
                tempsExecution[i] = tempsExecution[index];
                idProcessus[i] = idProcessus[index];

                tempsArrivee[index] = tmp;
                tempsExecution[index] = tmp2;
                idProcessus[index] = tmp3;
            }
        }
    }

    //application de FIFO
    for (int i = 0; i < nombreProcessus; i++)
    {
        if(!criteres.arrivee)
        {
            tabRecap[i].id = idProcessus[i];
            if (i == 0)
                tabRecap[i].tempsArret = /*tempsArrivee[i] + tempsExecution[i]*/0;
            else
                tabRecap[i].tempsArret = tabRecap[i-1].tempsSejour + tempsArrivee[i-1] - tempsArrivee[i];
            tabRecap[i].tempsSejour = tabRecap[i].tempsArret + tempsExecution[i] ;
            //tabRecap[i].tempsArret = tabRecap[i].tempsSejour - tempsArrivee[i];
        }
        else
        {
            tabRecap[i].id = idProcessus[i];
            if (i == 0)
                tabRecap[i].tempsSejour = tempsExecution[i];
            else
                tabRecap[i].tempsSejour = tabRecap[i-1].tempsSejour + tempsExecution[i];
            tabRecap[i].tempsArret = tabRecap[i].tempsSejour - tempsExecution[i];
        }
    }

    for (int i = 0; i < nombreProcessus; i++)
    {
        tempsMoyenSejour += tabRecap[i].tempsSejour;
        tempMoyenAttente += tabRecap[i].tempsArret;
    }
    tempsMoyenSejour /= nombreProcessus;
    tempMoyenAttente /= nombreProcessus;

}



void Ordonnancement::set_SJF_sans_tempsMoyenSejour()
{
    tempsMoyenSejour = 0;
    tempMoyenAttente = 0;

    tabRecap.clear();
    tabRecap.resize(nombreProcessus);

    int index, tmp, tmp2, tmp3;

    int prochainTempsProcesseur = 0, prochainProcessus = nombreProcessus;
    bool estTermine[nombreProcessus];

    //vector<int> tempsArret(nombreProcessus), tempsSejour(nombreProcessus);

    //Creation et remplissage des tableaux tempsArrivee et tempsExecution
    vector <int> tempsExecution(nombreProcessus), tempsArrivee(nombreProcessus), idProcessus(nombreProcessus);
    for(int i = 0; i < nombreProcessus; i++)
    {
        tempsExecution[i] = tableauProcessus[i]->get_tempsExecution();
        tempsArrivee[i] = tableauProcessus[i]->get_tempsArrivee();
        idProcessus[i] = tableauProcessus[i]->get_idProcessus();
    }

    //Tri des tableaux tempsArrivee et tempsExecution
    if(!criteres.arrivee)
    {
        for (int i = 0; i < nombreProcessus; i++)
        {
            index = i;

            for (int j = i+1; j < nombreProcessus; j++)
            {
                if(tempsArrivee[index] > tempsArrivee[j])
                    index =j;

                if (tempsArrivee[index] == tempsArrivee[j] && tempsExecution[index] > tempsExecution[j])
                    index = j;
            }
            if (index != i)
            {
                tmp = tempsArrivee[i];
                tmp2 = tempsExecution[i];
                tmp3 = idProcessus[i];

                tempsArrivee[i] = tempsArrivee[index];
                tempsExecution[i] = tempsExecution[index];
                idProcessus[i] = idProcessus[index];

                tempsArrivee[index] = tmp;
                tempsExecution[index] = tmp2;
                idProcessus[index] = tmp3;
            }
        }
    }

    //Application de SJF
    if(!criteres.arrivee)
    {
        tabRecap[0].tempsArret = 0;
        tabRecap[0].tempsSejour = tempsExecution[0];
        tabRecap[0].id = idProcessus[0];

        prochainTempsProcesseur  += tempsExecution[0];


        for (int i = 0; i < nombreProcessus; i++)
            estTermine[i] = false;
        estTermine[0] = true;

        for (int i = 1; i < nombreProcessus; i++)
        {

            prochainProcessus = nombreProcessus;
            for (int j = 0; j < nombreProcessus; j++)
            {
                if (tempsArrivee[j] <= prochainTempsProcesseur && !estTermine[j])
                {
                    if (prochainProcessus == nombreProcessus)
                        prochainProcessus = j;

                    if (tempsExecution[prochainProcessus] > tempsExecution[j])
                        prochainProcessus = j;
                }
            }

            estTermine[prochainProcessus] = true;

            tabRecap[i].tempsSejour = tempsExecution[prochainProcessus] + prochainTempsProcesseur - tempsArrivee[prochainProcessus];

            tabRecap[i].tempsArret = tabRecap[i].tempsSejour - tempsExecution[prochainProcessus];

            prochainTempsProcesseur  += tempsExecution[prochainProcessus];



            tabRecap[i].id = idProcessus[prochainProcessus];
        }
    }
    else
    {
        sort(tempsExecution.begin(), tempsExecution.end());
        for (int i = 0; i < nombreProcessus; i++)
        {
            tabRecap[i].id = idProcessus[i];
            if (i == 0)
                tabRecap[i].tempsSejour = tempsExecution[i];
            else
                tabRecap[i].tempsSejour = tabRecap[i-1].tempsSejour + tempsExecution[i];
            tabRecap[i].tempsArret = tabRecap[i].tempsSejour - tempsExecution[i];
        }
    }

    for(int i = 0; i < nombreProcessus; i++)
    {
        tempsMoyenSejour += tabRecap[i].tempsSejour;
        tempMoyenAttente += tabRecap[i].tempsArret;
    }
        tempsMoyenSejour /= nombreProcessus;
        tempMoyenAttente /= nombreProcessus;

}



void Ordonnancement::set_priorite_sans_tempsMoyenSejour()
{
    tempsMoyenSejour = 0;
    tempMoyenAttente = 0;

        tabRecap.clear();
        tabRecap.resize(nombreProcessus);

        int index, tmp, tmp2, tmp3, tmp4;

        //int increment = 0;

        int prochainTempsProcesseur = 0, prochainProcessus = nombreProcessus;
        bool estTermine[nombreProcessus];

        //vector<int> tempsArret(nombreProcessus), tempsSejour(nombreProcessus);

        vector <int> tempsExecution(nombreProcessus), tempsArrivee(nombreProcessus), priorite(nombreProcessus), idProcessus(nombreProcessus);
        for(int i = 0; i < nombreProcessus; i++)
        {
            tempsExecution[i] = tableauProcessus[i]->get_tempsExecution();
            tempsArrivee[i] = tableauProcessus[i]->get_tempsArrivee();
            priorite[i] = tableauProcessus[i]->get_priorite();
            idProcessus[i] = tableauProcessus[i]->get_idProcessus();
        }

        //Tri des tableaux tempsArrivee et tempsExecution
        for (int i = 0; i < nombreProcessus; i++)
        {
            index = i;
            for (int j = i+1; j < nombreProcessus; j++)
            {
                if (tempsArrivee[index] > tempsArrivee[j])
                    index = j;
            }
            if (index != i)
            {
                tmp = priorite[i];
                tmp2 = tempsExecution[i];
                tmp3 = tempsArrivee[i];
                tmp4 = idProcessus[i];

                priorite[i] = priorite[index];
                tempsExecution[i] = tempsExecution[index];
                tempsArrivee[i] = tempsArrivee[index];
                idProcessus[i] = idProcessus[index];

                priorite[index] = tmp;
                tempsExecution[index] = tmp2;
                tempsArrivee[index] = tmp3;
                idProcessus[index] = tmp4;
            }
        }

        //Application de priorite
        if(!criteres.arrivee)
        {

            for (int i = 0; i < nombreProcessus; i++)
            {
                index = i;
                for (int j = i+1; j < nombreProcessus; j++)
                {
                    if (priorite[index] >= priorite[j] && tempsArrivee[index] > tempsArrivee[j])
                        index = j;
                }
                if (index != i)
                {
                    tmp = priorite[i];
                    tmp2 = tempsExecution[i];
                    tmp3 = tempsArrivee[i];
                    tmp4 = idProcessus[i];

                    priorite[i] = priorite[index];
                    tempsExecution[i] = tempsExecution[index];
                    tempsArrivee[i] = tempsArrivee[index];
                    idProcessus[i] = idProcessus[index];

                    priorite[index] = tmp;
                    tempsExecution[index] = tmp2;
                    tempsArrivee[index] = tmp3;
                    idProcessus[index] = tmp4;
                }
            }

            tabRecap[0].tempsArret = tempsArrivee[0] + tempsExecution[0];
            tabRecap[0].tempsSejour = tabRecap[0].tempsArret - tempsArrivee[0];
            tabRecap[0].id = idProcessus[0];


            prochainTempsProcesseur  += tempsExecution[0];

            for (int i = 0; i < nombreProcessus; i++)
                estTermine[i] = false;
            estTermine[0] = true;

            for (int i = 1; i < nombreProcessus; i++)
            {
                prochainProcessus = nombreProcessus;
                for (int j = 0; j < nombreProcessus; j++)
                {
                    if (tempsArrivee[j] <= prochainTempsProcesseur && !estTermine[j])
                    {
                        if (prochainProcessus == nombreProcessus)
                            prochainProcessus = j;

                        if(priorite[prochainProcessus] > priorite[j])
                            prochainProcessus = j;
                    }
                }

                estTermine[prochainProcessus] = true;

                tabRecap[i].tempsArret = tempsExecution[prochainProcessus] + prochainTempsProcesseur;

                prochainTempsProcesseur  += tempsExecution[prochainProcessus];

                tabRecap[i].tempsSejour = tabRecap[i].tempsArret - tempsArrivee[prochainProcessus];

                tabRecap[i].id = idProcessus[prochainProcessus];

                tabRecap[i].tempsArret = tabRecap[i].tempsSejour - tempsArrivee[prochainProcessus];
            }

        }
        else
        {
            for (int i = 0; i < nombreProcessus; i++)
            {
                index = i;
                for (int j = i+1; j < nombreProcessus; j++)
                {
                    if (tempsArrivee[index] > tempsArrivee[j])
                        index = j;
                }
                if (index != i)
                {
                    tmp = priorite[i];
                    tmp2 = tempsExecution[i];
                    tmp3 = tempsArrivee[i];
                    tmp4 = idProcessus[i];

                    priorite[i] = priorite[index];
                    tempsExecution[i] = tempsExecution[index];
                    tempsArrivee[i] = tempsArrivee[index];
                    idProcessus[i] = idProcessus[index];

                    priorite[index] = tmp;
                    tempsExecution[index] = tmp2;
                    tempsArrivee[index] = tmp3;
                    idProcessus[index] = tmp4;
                }
            }

            for (int i = 0; i < nombreProcessus; i++)
            {
                tabRecap[i].id = idProcessus[i];
                if (i == 0)
                {
                    tabRecap[i].tempsSejour = tempsExecution[i];
                    tabRecap[i].tempsArret = tabRecap[i].tempsSejour;
                }
                else
                {
                    tabRecap[i].tempsSejour = tabRecap[i-1].tempsSejour + tempsExecution[i];
                    tabRecap[i].tempsArret = tabRecap[i].tempsSejour;
                }
            }
        }

        for(int i = 0; i < nombreProcessus; i++)
        {
            tempsMoyenSejour += tabRecap[i].tempsSejour;
            tempMoyenAttente += tabRecap[i].tempsArret;
        }
        tempsMoyenSejour /= nombreProcessus;
        tempMoyenAttente /= nombreProcessus;
}



void Ordonnancement::set_FIFO_avec_tempsMoyenSejour()
{
    int taille = 0, increment = 0, nbRestant = nombreProcessus;

        tempsMoyenSejour = 0;
        tempMoyenAttente = 0;

        tabRecap.clear();
        tabRecap.resize(nombreProcessus);

        tabHistorique.clear();


        int index, tmp, tmp2, tmp3;

        //vector<int> tempsArret(nombreProcessus), tempsSejour(nombreProcessus);

        //Creation et remplissage des tableaux tempsArrivee et tempsExecution
        vector <int> tempsExecution(nombreProcessus), tempsArrivee(nombreProcessus), idProcessus(nombreProcessus);
        for(int i = 0; i < nombreProcessus; i++)
        {
            tempsExecution[i] = tableauProcessus[i]->get_tempsExecution();
            tempsArrivee[i] = tableauProcessus[i]->get_tempsArrivee();
            idProcessus[i] = tableauProcessus[i]->get_idProcessus();

            taille += tempsExecution[i];
        }

        tabHistorique.resize(taille);



        //Tri des tableaux tempsArrivee et tempsExecution
        if(!criteres.arrivee)
        {
            for (int i = 0; i < nombreProcessus; i++)
            {
                index = i;
                for (int j = i+1; j < nombreProcessus; j++)
                {
                    if (tempsArrivee[index] > tempsArrivee[j])
                        index = j;
                }
                if (index != i)
                {
                    tmp = tempsArrivee[i];
                    tmp2 = tempsExecution[i];
                    tmp3 = idProcessus[i];

                    tempsArrivee[i] = tempsArrivee[index];
                    tempsExecution[i] = tempsExecution[index];
                    idProcessus[i] = idProcessus[index];

                    tempsArrivee[index] = tmp;
                    tempsExecution[index] = tmp2;
                    idProcessus[index] = tmp3;
                }
            }
        }

        while (increment < taille)
        {
            for(int i = 0; i < nbRestant; i++)
            {
                if(tempsExecution[i] != 0)
                {
                    tabHistorique[increment].id = idProcessus[i];
                    tabHistorique[increment].tempsExecution = 1;

                }
                else
                {
                    if (i != nbRestant-1)
                    {
                        for (int j = i; j < nbRestant-1; j++)
                        {
                            idProcessus[j] = idProcessus[j+1];
                            tempsExecution[j] = tempsExecution[j+1];
                        }

                        tabHistorique[increment].id = idProcessus[i];
                        tabHistorique[increment].tempsExecution = 1;
                    }
                    else
                    {
                        i = 0;
                        tabHistorique[increment].id = idProcessus[i];
                        tabHistorique[increment].tempsExecution = 1;
                    }

                    nbRestant--;


                }

                tempsExecution[i]--;
                increment++;

            }
        }

        for (int i = 0; i < nombreProcessus; i++)
        {
            tabRecap[i].id = tableauProcessus[i]->get_idProcessus();
            for (int j = 0; j < taille; j++)
            {
                if (tabRecap[i].id == tabHistorique[j].id)
                {
                    tabRecap[i].tempsSejour = j+1;
                    tabRecap[i].tempsArret = tabRecap[i].tempsSejour - tempsArrivee[i];
                }
            }
        }

        //tempsMoyenSejour = 0;

        for(int i = 0; i < nombreProcessus; i++)
        {
            tempsMoyenSejour += tabRecap[i].tempsSejour;
            tempMoyenAttente += tabRecap[i].tempsArret;
        }
        tempsMoyenSejour /= nombreProcessus;
        tempMoyenAttente /= nombreProcessus;
}



void Ordonnancement::set_SJF_avec_tempsMoyenSejour()
{
    tempsMoyenSejour = 0;

    int index, tmp, tmp2;

    int prochainTempsProcesseur = 0, prochainProcessus = nombreProcessus;
    bool estTermine[nombreProcessus];

    vector<int> tempsArret(nombreProcessus), tempsSejour(nombreProcessus);

    //Creation et remplissage des tableaux tempsArrivee et tempsExecution
    vector <int> tempsExecution(nombreProcessus), tempsArrivee(nombreProcessus);
    for(int i = 0; i < nombreProcessus; i++)
    {
        tempsExecution[i] = tableauProcessus[i]->get_tempsExecution();
        tempsArrivee[i] = tableauProcessus[i]->get_tempsArrivee();
    }

    //Tri des tableaux tempsArrivee et tempsExecution
    if(!criteres.arrivee)
    {
        for (int i = 0; i < nombreProcessus; i++)
        {
            index = i;

            for (int j = i+1; j < nombreProcessus; j++)
            {
                if (tempsArrivee[index] == tempsArrivee[j] && tempsExecution[index] > tempsExecution[j])
                    index = j;
            }
            if (index != i)
            {
                tmp = tempsArrivee[i];
                tmp2 = tempsExecution[i];

                tempsArrivee[i] = tempsArrivee[index];
                tempsExecution[i] = tempsExecution[index];

                tempsArrivee[index] = tmp;
                tempsExecution[index] = tmp2;
            }
        }
    }



    //Application de SJF
    if(!criteres.arrivee)
    {
        tempsArret[0] = tempsArrivee[0] + tempsExecution[0];
        tempsSejour[0] = tempsArret[0] - tempsArrivee[0];

        prochainTempsProcesseur  += tempsExecution[0];

        for (int i = 0; i < nombreProcessus; i++)
            estTermine[i] = false;
        estTermine[0] = true;

        for (int i = 0; i < nombreProcessus; i++)
        {
            prochainProcessus = nombreProcessus;
            for (int j = 0; j < nombreProcessus; j++)
            {
                if (tempsArrivee[j] <= prochainTempsProcesseur && !estTermine[j])
                {
                    if (prochainProcessus == nombreProcessus)
                        prochainProcessus = j;

                    if (tempsExecution[prochainProcessus] > tempsExecution[j])
                        prochainProcessus = j;
                }
            }

            estTermine[prochainProcessus] = true;

            tempsArret[prochainProcessus] = tempsExecution[prochainProcessus] + prochainTempsProcesseur;

            prochainTempsProcesseur  += tempsExecution[prochainProcessus];

            tempsSejour[prochainProcessus] = tempsArret[prochainProcessus] - tempsArrivee[prochainProcessus];
        }
    }
    else
    {
        sort(tempsExecution.begin(), tempsExecution.end());
        for (int i = 0; i < nombreProcessus; i++)
        {
            if (i == 0)
                tempsSejour[i] = tempsExecution[i];
            else
                tempsSejour[i] = tempsSejour[i-1] + tempsExecution[i];
        }
    }

    for(int i = 0; i < nombreProcessus; i++)
        tempsMoyenSejour += tempsSejour[i];
    tempsMoyenSejour /= nombreProcessus;
}







void Ordonnancement::set_quantum(int valeur)
{
    criteres.quantum = valeur;
}



void Ordonnancement::set_requisition(bool valeur)
{
    criteres.requisition = valeur;
}



void Ordonnancement::set_arrivee(bool valeur)
{
    criteres.arrivee = valeur;
}







float Ordonnancement::get_tempsMoyenSejour()
{
    return tempsMoyenSejour;
}



int Ordonnancement::get_quantum()
{
    return criteres.quantum;
}



vector<Recapitulatif> Ordonnancement::get_tableau()
{
    return tabRecap;
}







void Ordonnancement::afficher()
{
    vector <Recapitulatif> recup(nombreProcessus);
    recup = get_tableau();
    cout << idOrdonnancement << " : \n";
    for (int i = 0; i < nombreProcessus; i++)
    {
        cout << recup[i].id << " : " << recup[i].tempsSejour << " | " << recup[i].tempsArret << endl;
    }
    cout << endl;
}






int Ordonnancement::recherche_processus(int valeur)
{
    for(int i = 0; i < nombreProcessus; i++)
    {
        if(tableauProcessus[i]->get_idProcessus() == valeur)
            return i;
    }
    return 0;
}




Processus Ordonnancement::get_processus(int i)
{
    return *tableauProcessus[i];
}



float Ordonnancement::get_tempsMoyenAttente()
{
    return tempMoyenAttente;
}



void Ordonnancement::effacer_processus()
{
    for(int i =0; i < nombreProcessus; i++)
    {
        tableauProcessus[i] = NULL;
    }
}







