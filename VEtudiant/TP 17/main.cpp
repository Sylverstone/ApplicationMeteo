/*!\file
 * \brief Programme principal
 * \author Benjamin ALBOUY-KISSI
 */
#define NOMINMAX
#include <Windows.h>
#include <cmath>
#include <iostream>
#include <chrono>

#include "incLibGraph2.h"
#include "read.h"
#include "Text.h"
#include "Station.h"
#include "Rect.h"
#include "Graph.h"
#include "Image.h"
#include "Thermometre.h"

using namespace LibGraph2;
using highClock = std::chrono::high_resolution_clock;
/*!\brief Point d'entrée principal du programme
 *
 * \param[in] hInstance ignoré
 * \param[in] hPrevInstance ignoré
 * \param[in] lpCmdLine ignoré
 * \param[in] nCmdShow ignoré
 * \return 0
 */

//Class qui sert a trier les données dans un set d'objet graphique par ordre de priorité
struct trieParPriorite
{
    bool operator()(std::shared_ptr<CObjetGraphique> a, std::shared_ptr<CObjetGraphique> b) const
    {
        if (a->getPriorite() == b->getPriorite())
            return a < b;
        return a->getPriorite() > b->getPriorite();
    }
};

void showHelp()
{
    ILibGraph2* pLibgraph = GetLibGraph2Exp();
    pLibgraph->guiMessageBox("INFORMATION", "Bienvenue,\n\nLe graphique que vous allez voir est intéractif.\nPour l'instant le graphique se base sur des groupes de 10 ans (soit des décennies) mais vous pouvez changer ce chiffre en appuyant sur P\n\nBon chance.")
        ;
}

void changeAmplitudeOfDecades(std::shared_ptr<CGraph> graph)
{
    ILibGraph2* pLibgraph = GetLibGraph2Exp();
    int a = 0;
    if(pLibgraph->guiGetValue(a, "Saisie", "Entrez l'amplitude"))
        if (a >= 7 && a <= 20)
        {
            graph->GoBackData();
            graph->setNbYearInGroups(a);
            pLibgraph->askForRefresh();
        }            
}

int APIENTRY _tWinMain(HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPTSTR lpCmdLine,
    int nCmdShow)
{
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);
#ifdef _DEBUG
    _CrtMemState mem1, mem2, memdiff;
#endif
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
    _CrtMemCheckpoint(&mem1);
    {
        
        ILibGraph2* pLibgraph = GetLibGraph2();

        CStation station;
        readCSV("aigoual_Mensuel.csv", station);
        showHelp();
        size_t nbYearInGroups = 14;
        CStation::sDonne data = station.getGroupedData(nbYearInGroups);

        evt e;
        CSize size = pLibgraph->getSize();

        std::shared_ptr<CGraph> graph = std::make_shared<CGraph>( data,nbYearInGroups,station,100,200 );

        float max = CStation::getMax(graph->getSDonne());

        std::shared_ptr<CThermometre> Thermometre = std::make_shared<CThermometre>(CStation::getMoyenne(graph->getSDonne()), CStation::getMax(graph->getSDonne()),1250.f,200.f);

        CImageQuit imageQuit{"quit.png",size.m_fWidth - 60,10,50,50};
        std::set<std::shared_ptr<CObjetGraphique>, trieParPriorite> AppComponents = { graph,
            std::make_shared<CImageQuit>(imageQuit), Thermometre};

        pLibgraph->show(size);

        CText title{"Bienvenue sur notre App",MakeARGB(255,255,255,255),30,size };
        highClock::time_point start = highClock::now();

        float rondX = 0;
        float rondY = 0;
        bool ctrlActive = false;
        bool mouseDown = false;
        bool MoveGraph = false;
        const std::string helpConsigne =
            "CTRL+Z pour revenir en arrière\n"
            "P pour changer l'amplitude des données\n"
            "Click sur un batton pour avoir les détails sur la décennie";
        CText textConsigne(helpConsigne, MakeARGB(255, 255, 255, 255), 15, CSize{ 0,0 });
        CText ctrlSee("", MakeARGB(255, 0, 0, 0), 10, CSize{0,0});
        CText mouseDownSee = ctrlSee;
        
        while (pLibgraph->waitForEvent(e))
        {
            Thermometre->setTempMax(CStation::getMax(graph->getSDonne()));
            Thermometre->setTempMoy(CStation::getMoyenne(graph->getSDonne()));
            switch (e.type) //En fonction du type du dernier événement
            {
                case evt_type::evtRefresh:
                    pLibgraph->beginPaint();                   
                    pLibgraph->drawBitmap("fond.jpg", CPoint{0,0},CPoint{},2,0);
                    //cursor
                    pLibgraph->drawEllipse(CRectangle{ CPoint{rondX,rondY}, CSize{20,20} });
                    //SET le text
                    ctrlSee = ctrlActive == true ? "CTRL : TRUE" : "CTRL : FALSE";
                    //SET la couleur
                    ctrlSee = ctrlActive == true ? MakeARGB(255, 0, 255, 0) : MakeARGB(255, 255, 0, 0);
                    mouseDownSee = mouseDown == true ? "MOUSE DOWN" : "MOUSE UP";
                    mouseDownSee = mouseDown == true ? MakeARGB(255, 0, 255, 0) : MakeARGB(255, 255, 0, 0);
                    mouseDownSee.draw({ 10,30 });
                    ctrlSee.draw({ 10,10 });
                    for (std::shared_ptr component : AppComponents)
                    {
                        //pLibgraph->drawRectangle(component->getRect());
                        component->draw();               
                    }                    
                    title.draw({ 0,10 }, true);
                    textConsigne.draw({ graph->X(),graph->bottom() + 100});
                    //Thermo.afficher();

                    pLibgraph->endPaint();//Raffraichissement de l'affichage (tout redessiner)
                    pLibgraph->askForRefresh();
                    break;                
                        
                case evt_type::evtKeyDown:
                    switch (e.vkKeyCode)
                    {
                    case 'P':
                        changeAmplitudeOfDecades(graph);
                        break;

                    case 'Z':
                        //CTRL+Z pour reculer dans le graph
                        if (ctrlActive)
                        {
                            for (std::shared_ptr<CObjetGraphique> components : AppComponents)
                            {
                                std::shared_ptr<CGraph> tgraph = std::dynamic_pointer_cast<CGraph>(components);
                                //verifier qu'on a atteint le graph
                                if (tgraph != nullptr)
                                   tgraph->GoBackData();                                
                            }
                        }
                        break;

                    //Echap
                    case 27:
                        ReleaseLibGraph2();
                        exit(EXIT_SUCCESS);
                        break;

                    //CTRL
                    case 162:
                        ctrlActive = true;
                        break;

                    default:
                        break;
                    }
                    break;

                case evt_type::evtKeyUp:
                    ctrlActive = false;
                    break;

                case evt_type::evtMouseDown:
                    mouseDown = true;
                    //Verifier la collisions avec tout les composents graphiques
                    for (std::shared_ptr component : AppComponents)
                    {
                        float x = static_cast<float>(e.x);
                        float y = static_cast<float>(e.y);
                        if (component->collide(CRectangle{ CPoint{x,y},CSize{10,10} }))                        
                            component->interact(x,y);                        
                    }                   
                    break;

                case evt_type::evtMouseUp:
                    graph->setMoveGraph(false);
                    mouseDown = false;

                case evt_type::evtMouseMove:
                    if (highClock::now() - start >= std::chrono::milliseconds(1))
                    {
                        start = highClock::now();
                        rondX = static_cast<float>(e.x);
                        rondY = static_cast<float>(e.y);
                        if (mouseDown && graph->getMoveGraph())
                        {
                            graph->setX(rondX); 
                            graph->setY(rondY);
                        }                                                    
                    }
                    break;

                default:
                    break;
            }
           
            
            
        }
        
        ReleaseLibGraph2();
        _CrtMemCheckpoint(&mem2);
        if (_CrtMemDifference(&memdiff, &mem1, &mem2))
        {
            
            _CrtMemDumpAllObjectsSince(&mem1);
            GetLibGraph2()->guiMessageBox("Fuites mémoires !", "Des fuites mémoires ont été détectées, vérifiez vos allocations et désallocations !", msgbtn_types::MsgBtnOK, msgicon_types::MsgIcnStop);
            ReleaseLibGraph2();
        }
        return 0;
    }
}