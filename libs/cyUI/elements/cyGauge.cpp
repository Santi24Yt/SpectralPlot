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
#include <string>


CyGauge::CyGauge(std::string n, std::string u, bool small)
{
  name = n;
  unit = u;
  title = "Gauge "+name;
  flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoResize;
  if (small)
  {
    radiusnum = 60.0f;
    thicknum = 3.0f;
    radiuscol = 15.0f;
    thickcol = 7.0f;
    tickwidth = 2.0f;
    tickheight = 8.0f;
    needlerad = 5;
  }
  initialSize = ImVec2((radiusnum+thickcol)*2+20, (radiusnum+thickcol)*2+30);
}

CyGauge::CyGauge(std::string n, std::string u, float vmin, float vmax, int ntick, bool small)
  : CyGauge(n, u, small)
{
  valmin = vmin;
  valmax = vmax;
  val = valmin;
  nticks = ntick;
  step = (valmax-valmin)/(float)(nticks);
}

CYRETCODE CyGauge::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImVec2 wc = windowCenter();

  gradientArc(radiuscol, thickcol,
              _anglemin, _anglemax,
              colors,
              wc, 50);

  float angle = ((val * _absangle)/valmax) - _anglemin;

  if (angle+_anglemin > _absangle)
  {
    if (_anim++ >= 15)
    {
      angle = _absangle-_anglemin;
      _anim = 0;
    } else {
      angle = (_absangle * (1.0f + (float)_anim/300.0f))-_anglemin;
    }
  }

  std::vector<ImVec2> needle;
  needle.push_back(wc);
  needle.push_back(ImVec2(wc.x+needlerad,wc.y-needlerad));
  needle.push_back(ImVec2(wc.x, wc.y-radiusnum+thicknum+5));
  needle.push_back(ImVec2(wc.x-needlerad,wc.y-needlerad));
  
  rotate(needle, angle, wc);

  filledPoly(needle, needlecolor);

  numeratedArc(radiusnum, thicknum,
    _anglemin, _anglemax,
    colnum,
    tickwidth, tickheight, nticks, step,
    wc);

  ImVec2 namepos = absToRel(wc);
  namepos.y -= radiusnum + ImGui::CalcTextSize(title.c_str()).y;
  centeredText(name, namepos);
  
  ImVec2 unitpos = absToRel(wc);
  unitpos.y += 30;
  centeredText(unit, unitpos);

  std::string valtext = "-1";
  std::stringstream ss;

  ss << std::fixed << std::setprecision(4) << val;
  valtext = ss.str();

  ImVec2 valpos = absToRel(wc);
  valpos.y += radiusnum;
  centeredText(valtext+" "+unit, valpos, valcolor);

  return r;
}

void CyGauge::setValMin(float vm)
{
  valmin = vm;
}

float CyGauge::getValMin()
{
  return valmin;
}

void CyGauge::setValMax(float vm)
{
  valmax = vm;
}

float CyGauge::getValMax()
{
  return valmax;
}

void CyGauge::setVal(float v)
{
  val = v;
}

float CyGauge::getVal()
{
  return val;
}

void CyGauge::setNticks(int n)
{
  nticks = n;
}

int CyGauge::getNticks()
{
  return nticks;
}

float CyGauge::getStep()
{
  return step;
}

void CyGauge::setUnit(std::string u)
{
  unit = u;
}

std::string CyGauge::getUnit()
{
  return unit;
}

void CyGauge::setName(std::string n)
{
  name = n;
}

std::string CyGauge::getName()
{
  return name;
}

void CyGauge::setColNum(ImColor c)
{
  colnum = c;
}

void CyGauge::setColors(std::vector<ImColor> cs)
{
  colors = cs;
}

void CyGauge::setColNeedle(ImColor c)
{
  needlecolor = c;
}

void CyGauge::setColorVal(ImColor c)
{
  valcolor = c;
}
