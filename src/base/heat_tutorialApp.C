#include "heat_tutorialApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
heat_tutorialApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

heat_tutorialApp::heat_tutorialApp(const InputParameters & parameters) : MooseApp(parameters)
{
  heat_tutorialApp::registerAll(_factory, _action_factory, _syntax);
}

heat_tutorialApp::~heat_tutorialApp() {}

void
heat_tutorialApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<heat_tutorialApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"heat_tutorialApp"});
  Registry::registerActionsTo(af, {"heat_tutorialApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
heat_tutorialApp::registerApps()
{
  registerApp(heat_tutorialApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
heat_tutorialApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  heat_tutorialApp::registerAll(f, af, s);
}
extern "C" void
heat_tutorialApp__registerApps()
{
  heat_tutorialApp::registerApps();
}
