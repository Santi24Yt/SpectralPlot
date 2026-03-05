#include "cyRETCODE.h"
#include "functions.h"
#include "cyUI.h"
#include "imgui.h"
#include "implot3d.h"
#include "raylib.h"

#include "r3d/r3d.h"

#include <cmath>
#include <iostream>
#include <sstream>

#include <random>
#include <vector>

int main()
{
    std::vector<PortInfo> serialDevicesInfo = getSerialDevicesInfo();
    Serial serial1;
    Serial serial2;

    std::random_device rd;
    std::mt19937 engine(rd()); 
    std::uniform_int_distribution<int> dist(0, 2048);
    std::uniform_int_distribution<int> mean(285, 1500);
    std::uniform_int_distribution<int> stdv(40, 300);
    static int nmes = 0;

    Winp window = createWindow(1851, 975, "SpectralPlot", 30, FLAG_WINDOW_RESIZABLE);
    window->SetSize(1851,975);
    CyUI cy;

    cy.menubar.setDevices(serialDevicesInfo);
    cy.menubar.setSerialPort(&serial1);

    // Layout

    CyBar npixx{"# pixeles x", 50.0f, false};
    npixx.setInitialPos(ImVec2(5, 35));
    npixx.setInitialSize(ImVec2(607, -1));
    cy.addElement("npixx", &npixx);

    CyBar npixy{"# pixeles y", 50.0f, false};
    npixy.setInitialPos(ImVec2(5, 120));
    npixy.setInitialSize(ImVec2(607, -1));
    cy.addElement("npixy", &npixy);

    CyBar umpp{"µm/pixel", 50.0f, true};
    umpp.setInitialPos(ImVec2(5, 205));
    umpp.setInitialSize(ImVec2(607, -1));
    cy.addElement("umpp", &umpp);

    CyBar vel{"feedrate mm/s", 80.0f, false};
    vel.setInitialPos(ImVec2(5, 290));
    vel.setInitialSize(ImVec2(607, -1));
    cy.addElement("vel", &vel);

    CyRollPlot intens{"Intensity average", "", ""};
    intens.setInitialPos(ImVec2(5, 375));
    intens.setInitialSize(ImVec2(607, 204));
    cy.addElement("intens", &intens);

    CySpectralPlot spectr{"Spectrogram", "", "THz"};
    spectr.setInitialPos(ImVec2(5, 585));
    spectr.setInitialSize(ImVec2(607, 308));
    cy.addElement("spectr", &spectr);

    CyEmpty temp{"Temp"};
    temp.setInitialPos(ImVec2(622, 35));
    temp.setInitialSize(ImVec2(607, 460));
    cy.addElement("temp", &temp);

    CySpectralRaySurf specsurf{"test", "", "", "", ImVec2(607, 460)};
    specsurf.setInitialPos(ImVec2(1239, 500));
    specsurf.loadSurf();
    cy.addElement("specsurf", &specsurf);

    CySerialCombo leveladc{"Laser level device"};
    leveladc.setInitialPos(ImVec2(5, 898));
    leveladc.setInitialSize(ImVec2(607, -1));
    leveladc.setDevices(serialDevicesInfo);
    leveladc.setSerialPort(&serial2);
    cy.addElement("leveladc", &leveladc);

    CyRaySurf surf{"Laser Level", "", "", "", ImVec2(607, 460)};
    surf.setInitialPos(ImVec2(622, 500));
    surf.loadSurf();
    cy.addElement("surf", &surf);

    CyBar quant{"n freq", 5.0f, true};
    quant.setInitialPos(ImVec2(1239, 415));
    quant.setInitialSize(ImVec2(607, -1));
    quant.setMax(2048);
    cy.addElement("quant", &quant);

    while (!window->ShouldClose())
    {
        startFrame(window);

        if (serial1.isOpen())
        {
            if (serial1.available())
            {
                std::string line = serial1.readline();
                std::cout << line;
                std::vector<std::string> elems;
                std::string elem;
                std::stringstream ss(line);
                while (std::getline(ss, elem, ','))
                {
                    elems.push_back(elem);
                }
            }
        }

        cy.getRollPlot("intens")->addPoint(nmes++, dist(engine));

        if (nmes % 500 == 0)
        {
            int meanv = mean(engine);
            int stdvv = stdv(engine);
            float dx = (float)(1500-285)/2048.0f;
            
            std::vector<ImVec2> d;
            for (int i = 0; i < 2048; i++)
            {
                float x = 285.0f + dx*i;
                float y = 60536.0f * exp(-powf(x-meanv, 2.0f)/(2*powf(stdvv,2.0f)));
                y += dist(engine)*2;
                d.push_back(ImVec2(x, y));
            }

            cy.getSpectralPlot("spectr")->setData(d);

            int i = 0;
            for (int x = 0; x < 50; x++)
            {
                for (int y = 0; y < 50; y++)
                {
                    cy.getSurf("surf")->setzelem(x, y, dist(engine));
                }
            }
            cy.getSurf("surf")->updateSurf();

            // cy.specsurf.xdatas.clear();
            // cy.specsurf.ydatas.clear();
            // cy.specsurf.zdatas.clear();

            // for (int i = 0; i < (int)cy.quant.val; i++)
            // {
            //     std::vector<float> xdata;
            //     std::vector<float> ydata;
            //     std::vector<float> zdata;

            //     for (int x = 0; x < 50; x++)
            //     {
            //         for (int y = 0; y < 50; y++)
            //         {
            //             xdata.push_back(x);
            //             ydata.push_back(y);
            //             zdata.push_back(dist(engine));
            //         }
            //     }

            //     cy.specsurf.xdatas.push_back(xdata);
            //     cy.specsurf.ydatas.push_back(ydata);
            //     cy.specsurf.zdatas.push_back(zdata);
            // }
        }

        std::vector<CYRETCODE> rs = cy.updateAll();
        for (CYRETCODE r : rs)
        {
            switch (r) {
                case CYRETCODE::OK:
                    break;

                case CYRETCODE::NO_PORTS:
                    serialDevicesInfo = getSerialDevicesInfo();
                    cy.menubar.setDevices(serialDevicesInfo);
                    break;
                
                case CYRETCODE::RESETALL:
                    cy.resetAll();
                    break;
            }
        }

        ImGui::ShowDemoWindow();

        ImPlot::ShowDemoWindow();

        ImPlot3D::ShowDemoWindow();

        ImGui::ShowMetricsWindow();
        ImPlot::ShowMetricsWindow();
        ImPlot3D::ShowMetricsWindow();

        endFrame(window);
    }

    closeWindow(window);
    return 0;
}
