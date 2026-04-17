//**************************** STUDENT MANAGEMENT *****************************
// File    : main.c
//*****************************************************************************

//******************************* Include Files *******************************
#include "platformTypes.h"
#include "student.h"

//******************************* Global Types ********************************

//***************************** Global Constants ******************************

//***************************** Local Constants *******************************

//***************************** Global Variables ******************************

//***************************** Type Definitions ******************************

//**************************** Forward Declarations ***************************
extern bool menuMain(void);

//******************************.FUNCTION_HEADER.******************************
//Purpose : Main entry point for the application.
//Inputs  : None
//Outputs : None
//Return  : Returns 0 on successful execution.
//*****************************************************************************
int main(void) 
{
    while (menuMain() == TRUE)
    {
             ;
    }

    return 0;
}
