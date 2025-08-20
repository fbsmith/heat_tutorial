//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "heat_tutorialTestApp.h"
#include "heat_tutorialApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
heat_tutorialTestApp::validParams()
{
  InputParameters params = heat_tutorialApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

heat_tutorialTestApp::heat_tutorialTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  heat_tutorialTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

heat_tutorialTestApp::~heat_tutorialTestApp() {}

void
heat_tutorialTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  heat_tutorialApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"heat_tutorialTestApp"});
    Registry::registerActionsTo(af, {"heat_tutorialTestApp"});
  }
}

void
heat_tutorialTestApp::registerApps()
{
  registerApp(heat_tutorialApp);
  registerApp(heat_tutorialTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
heat_tutorialTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  heat_tutorialTestApp::registerAll(f, af, s);
}
extern "C" void
heat_tutorialTestApp__registerApps()
{
  heat_tutorialTestApp::registerApps();
}
