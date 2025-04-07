/*!\file
 * \brief Programme principal
 * \author Benjamin ALBOUY-KISSI
 */
#define NOMINMAX
#include <Windows.h>
#include "incLibGraph2.h"
#include <cmath>
#include <iostream>
#include "read.h"
#include "Text.h"
#include "Station.h"
#include "Rect.h"

using namespace LibGraph2;

/*!\brief Point d'entrée principal du programme
 *
 * \param[in] hInstance ignoré
 * \param[in] hPrevInstance ignoré
 * \param[in] lpCmdLine ignoré
 * \param[in] nCmdShow ignoré
 * \return 0
 */

void calculListeRect(const CStation::sDonne data, CStation station, int nbYearInGroups, float tempMax, std::vector<std::shared_ptr<CRect>>& listeRect)
{
    for (CStation::sDonne::const_iterator it = data.begin(); it != data.end(); it++)
    {
        CStation::sDonne dataOfRectangle = station.getDataDecennie((*it)->getDate()->getAnnee(), nbYearInGroups);
        CRect rect{ MakeARGB(255, 255, 0, 0), (*it)->getTemp(), tempMax, dataOfRectangle, (*it)->getTemp() };
        listeRect.push_back(
            std::make_shared<CRect>(rect)
        );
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
        //std::vector<std::string> data = readCSV("aigoual_Mensuel.csv");


        CStation station;
        readCSV("aigoual_Mensuel.csv", station);
        
        int nbYearInGroups = 10;
        CStation::sDonne data = station.getGroupedData();

        
        float tempMax = CStation::getMax(data);

        std::vector<std::shared_ptr<CRect>> listeRect;

        float xGraph = 100;
        float yGraph = 500;
        float espaceBetween = 70.f;
        
        
        float deltaX = xGraph;
        calculListeRect(data, station, nbYearInGroups, tempMax, listeRect);
        float graphWidth = (20.f + espaceBetween) * (static_cast<float>(listeRect.size()) - 1);
        std::cout << graphWidth << "\n";
        evt e;
        CSize size = pLibgraph->getSize();

        pLibgraph->show(size);

        CText title{"aigoual_Mensuel",MakeARGB(255,255,0,0),10,size };
        

       
        std::shared_ptr<CStation::sDonne> lastData = nullptr;

        while (pLibgraph->waitForEvent(e))
        {
            float deltax = xGraph;
            switch (e.type) //En fonction du type du dernier événement
            {
                case evt_type::evtRefresh:
                    pLibgraph->beginPaint();
                    
                    for (int i = 0; i < listeRect.size(); i++)
                    {

                        float x = deltax;
                        float y = yGraph;
                        
                        CSize size{ listeRect[i]->getWidth(),listeRect[i]->getHauteur()};
                        CPoint topLeft{ deltax, y - size.m_fHeight };
                        listeRect[i]->setX(topLeft.m_fX);
                        listeRect[i]->setY(topLeft.m_fY);
                        pLibgraph->drawRectangle(CRectangle{ topLeft,size });
                        deltax += espaceBetween;
                    }
                    pLibgraph->endPaint();//Raffraichissement de l'affichage (tout redessiner)
                    break;

                case evt_type::evtKeyDown:
                    switch (e.vkKeyCode)
                    {
                    case 'P':
                        if (lastData != nullptr)
                        {
                            data = *lastData;
                            listeRect = {};
                            calculListeRect(data, station, nbYearInGroups, tempMax, listeRect);
                            lastData = nullptr;
                        }
                        break;
                    default:
                        break;
                    }
                    break;

                
                case evt_type::evtMouseDown:
                    for (std::shared_ptr<CRect> batton : listeRect)
                    {
                        /*
                        batton->X() < e.x + 10 &&
                            batton->X() + batton->getWidth() > e.x &&
                            batton->Y() < e.y + 10 &&
                            batton->Y() + batton->getHauteur() > e.y*/
                        float x = static_cast<float>(e.x);
                        float y = static_cast<float>(e.y);
                        if (batton->collision(CRectangle{CPoint{x,y},CSize{10,10}}))
                        {
                            lastData = std::make_shared<CStation::sDonne>(data);
                            listeRect = {};
                            float tempMax = CStation::getMax(batton->getPlage());
                            calculListeRect(batton->getPlage(), station, nbYearInGroups, tempMax, listeRect);
                        }
                    }
                    break;

                case evt_type::evtMouseMove:
                    break;
            }
            pLibgraph->askForRefresh();
            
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