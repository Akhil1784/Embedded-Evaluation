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
#define EXIT_SUCCESS_CODE    0
#define EXIT_FAILURE_CODE    1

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
    int iRetVal = EXIT_SUCCESS_CODE;
    bool bSystemRunning = TRUE;

    while (bSystemRunning == TRUE)
    {
        bSystemRunning = menuMain();
    }

    printf("\nSystem shutting down. \n");

    return iRetVal;
}
