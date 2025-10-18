#include "chickApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
chickApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

chickApp::chickApp(const InputParameters & parameters) : MooseApp(parameters)
{
  chickApp::registerAll(_factory, _action_factory, _syntax);
}

chickApp::~chickApp() {}

void
chickApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<chickApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"chickApp"});
  Registry::registerActionsTo(af, {"chickApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
chickApp::registerApps()
{
  registerApp(chickApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
chickApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  chickApp::registerAll(f, af, s);
}
extern "C" void
chickApp__registerApps()
{
  chickApp::registerApps();
}
