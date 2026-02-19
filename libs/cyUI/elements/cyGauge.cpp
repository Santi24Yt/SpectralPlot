#include "cyGauge.h"
#include "cyRETCODE.h"
#include "util/arcs.h"
#include "util/center.h"
#include "util/text.h"
#include "util/poly.h"
#include "util/transform.h"
#include <iomanip>
#include <sstream>
#include <iostream>

CyGauge::CyGauge()
{

}

CYRETCODE CyGauge::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2((radiusnum+thickcol)*2, (radiusnum+thickcol)*2+15));
  ImGui::Begin(("#Gauge "+title).c_str(), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoResize);

  ImVec2 wc = windowCenter();
  wc.y += 15;

  gradientArc(radiuscol, thickcol,
              _anglemin, _anglemax,
              colors,
              wc);

  std::vector<ImVec2> pts;
  pts.push_back(wc);
  pts.push_back(ImVec2(wc.x+10,wc.y-10));
  pts.push_back(ImVec2(wc.x, wc.y-radiusnum+thicknum+5));
  pts.push_back(ImVec2(wc.x-10,wc.y-10));

  float angle = ((val * _absangle)/valmax) - _anglemin;
  std::cout << angle << '\n';

  rotate(pts, angle, wc);

  filledPoly(pts, ImColor(255, 0, 0));

  numeratedArc(radiusnum, thicknum,
    _anglemin, _anglemax,
    colnum,
    tickwidth, tickheight, nticks, step,
    wc);

  ImVec2 unitpos = absToRel(wc);
  unitpos.y += 30;
  centeredText(unit, unitpos);
  centeredText(title, ImVec2(unitpos.x, ImGui::CalcTextSize(title.c_str()).y));
  unitpos.y += 15;

  std::string valtext = "-1";
  std::stringstream ss;

  ss << std::fixed << std::setprecision(2) << val;
  valtext = ss.str();
  centeredText(valtext, unitpos, ImColor(255, 255, 0));
    

  ImGui::End();

  return r;
}

void CyGauge::setVal(float v)
{
  val = v;
}