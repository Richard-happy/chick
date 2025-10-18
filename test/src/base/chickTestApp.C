//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "chickTestApp.h"
#include "chickApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
chickTestApp::validParams()
{
  InputParameters params = chickApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

chickTestApp::chickTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  chickTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

chickTestApp::~chickTestApp() {}

void
chickTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  chickApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"chickTestApp"});
    Registry::registerActionsTo(af, {"chickTestApp"});
  }
}

void
chickTestApp::registerApps()
{
  registerApp(chickApp);
  registerApp(chickTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
chickTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  chickTestApp::registerAll(f, af, s);
}
extern "C" void
chickTestApp__registerApps()
{
  chickTestApp::registerApps();
}
