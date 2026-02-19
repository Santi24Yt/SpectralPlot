#include "cyRETCODE.h"
#include "functions.h"
#include "cyUI.h"
#include "imgui.h"
#include "implot3d.h"
#include "raylib.h"

#include <cmath>
#include <iostream>
#include <sstream>

#include <random>
#include <vector>

int main()
{
    std::vector<PortInfo> serialDevicesInfo = getSerialDevicesInfo();
    Serial serial1;

    std::random_device rd;
    std::mt19937 engine(rd()); 
    std::uniform_int_distribution<int> dist(0, 2048);
    std::uniform_int_distribution<int> mean(285, 1500);
    std::uniform_int_distribution<int> stdv(40, 300);
    static int nmes = 0;

    Winp window = createWindow(1851, 975, "SpectralPlot", 144, FLAG_WINDOW_RESIZABLE);
    window->SetSize(1851,975);
    CyUI cy;

    cy.setSerialDevicesInfo(serialDevicesInfo);
    cy.setSerialP(&serial1);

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

        cy.intens.addPoint(nmes++, dist(engine));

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

            cy.spectr.setData(d);

            cy.surf.xdata.clear();
            cy.surf.ydata.clear();
            cy.surf.zdata.clear();

            int i = 0;
            for (int x = 0; x < 50; x++)
            {
                for (int y = 0; y < 50; y++)
                {
                    cy.surf.xdata.push_back(x);
                    cy.surf.ydata.push_back(y);
                    cy.surf.zdata.push_back(i++ % 2048);
                }
            }

            cy.specsurf.xdatas.clear();
            cy.specsurf.ydatas.clear();
            cy.specsurf.zdatas.clear();

            for (int i = 0; i < (int)cy.quant.val; i++)
            {
                std::vector<float> xdata;
                std::vector<float> ydata;
                std::vector<float> zdata;

                for (int x = 0; x < 50; x++)
                {
                    for (int y = 0; y < 50; y++)
                    {
                        xdata.push_back(x);
                        ydata.push_back(y);
                        zdata.push_back(dist(engine));
                    }
                }

                cy.specsurf.xdatas.push_back(xdata);
                cy.specsurf.ydatas.push_back(ydata);
                cy.specsurf.zdatas.push_back(zdata);
            }
        }

        std::vector<CYRETCODE> rs = cy.updateAll();
        for (CYRETCODE r : rs)
        {
            switch (r) {
                case CYRETCODE::OK:
                    break;

                case CYRETCODE::NO_PORTS:
                    serialDevicesInfo = getSerialDevicesInfo();
                    cy.setSerialDevicesInfo(serialDevicesInfo);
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
