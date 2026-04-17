//**************************** STUDENT MANAGEMENT *****************************
// File    : menu.c
//*****************************************************************************


//******************************* Include Files *******************************
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include "student.h"
#include "menu.h"

//******************************* Global Types ********************************

//***************************** Global Constants ******************************

//***************************** Local Constants *******************************

//***************************** Global Variables ******************************

//***************************** Local Variables *******************************

//**************************** Forward Declarations ***************************
typedef bool (*menuHandler_t)(void);
static bool menuStudentOverview(void);
static bool menuAddStudent(void);
static bool menuListStudent(void);
static bool menuDeleteStudent(void);
static bool menuListSearchByName(void);
static bool menuListSortByName(void);
static bool menuListSortByRoll(void);
static bool menuListSortByRank(void);
static bool menuDeleteByName(void);
static bool menuDeleteByRoll(void);
static bool menuDeleteAll(void);

static const menuHandler_t mainMenuTable[] = {
    menuStudentOverview,
    menuAddStudent,
    menuListStudent,
    menuDeleteStudent
};

//******************************.FUNCTION_HEADER.******************************
//Purpose : Main menu handler for the student management system.
//Inputs  : None
//Outputs : Displays menu options and processes user selections.
//Return  : Returns true to continue showing the menu, false to exit.
//*****************************************************************************
bool menuMain(void) 
{
    uint32 choice = 0U;     
    bool bContinue = TRUE;

    printf("\n1.Overview 2.Add 3.List 4.Delete 0.Exit: ");

    if (scanf("%lu", &choice) == 1U)
    {
        switch (choice) 
        {
            case 0U:
            {
                bContinue = FALSE;
                break;
            }

            case 1U:
            case 2U:
            case 3U:
            case 4U:
            {
                (void)mainMenuTable[choice - 1U]();
                break;
            }

            default:
            {
                printf("Invalid selection.\n");
                break;
            }
        }
    }
    else
    {
        printf("Input Error.\n");
    }

    return bContinue;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays an overview of the student database, including total count.
//Inputs  : None
//Outputs : Prints the total number of students registered in the system.
//Return  : Returns true after displaying the overview.
//*****************************************************************************
static bool menuStudentOverview(void)
{
    uint32 ulCount = 0U;
    uint8 aucAvgMarks[SUBJECT_COUNT] = {0U}; 
    
    (void)studentGetCount(&ulCount);
    (void)studentGetAvgMarksOfSubjects(aucAvgMarks);
    
    printf("\n--- SYSTEM OVERVIEW ---");
    printf("\nTotal Students registered: %lu", (unsigned long)ulCount);
    
    for (uint32 i = 0U; i < SUBJECT_COUNT; i++)
    {
        printf("\nSubject %lu Average: %u", (unsigned long)i + 1U, aucAvgMarks[i]);
    }
    
    printf("\n-----------------------\n");
    
    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays a submenu for deleting student records and user selections.  
//Inputs  : None
//Outputs : Presents delete options and processes user input for deletion.
//Return  : Returns true after handling the delete submenu operations.
//*****************************************************************************
static bool menuAddStudent(void) 
{
    student stNew = {0}; 
    uint32 ulSum = 0U; 
    float fAvg = 0.0f;
    bool blStatus = FALSE;

    printf("\n[ADD STUDENT]\n");
    printf("Enter Name and Roll Number: ");

    if (scanf("%49s %lu", (char*)stNew.name, &stNew.rollNumber) == 2)
    {
        bool blInputOk = TRUE;
        for(uint32 i = 0U; i < SUBJECT_COUNT; i++) 
        {
            printf("Mark %lu: ", (unsigned long)(i + 1U));
            if (scanf("%lu", &stNew.marks[i]) != 1)
            {
                blInputOk = FALSE;
                break; 
            }
        }

        if (blInputOk == TRUE)
        {
            (void)studentCalcSum(&stNew, &ulSum);
            (void)studentCalcAverage(&stNew, &fAvg);
            (void)studentCalcGrades(&stNew, (uint8*)0);
            blStatus = studentAdd(&stNew);
        }
    }
    else 
    {
        printf("Invalid Input.\n");
    }

    return blStatus; 
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays a submenu for listing student records and user selections. 
//Inputs  : None
//Outputs : Presents listing options and processes user input for listing.
//Return  : Returns true after handling the list submenu operations.
//*****************************************************************************
static bool menuListStudent(void) 
{
    uint32 ulSubChoice = 0U; 

    printf("\n--- LISTING OPTIONS ---");
    printf("\n1. Search by Name");
    printf("\n2. Sort by Name");
    printf("\n3. Sort by Roll Number");
    printf("\n4. Sort by Rank");
    printf("\n0. Back");
    printf("\nSelection: ");

    if (scanf("%lu", &ulSubChoice) == 1U) 
    {
        switch (ulSubChoice) 
        {
            case 1U:
            {
                (void)menuListSearchByName();
                break;
            }
            case 2U:
            {
                (void)menuListSortByName();
                break;
            }
            case 3U:
            {
                (void)menuListSortByRoll();
                break;
            }
            case 4U:
            {
                (void)menuListSortByRank();
                break;
            }
            case 0U:
            {
                break;
            }
            default:
            {
                printf("Invalid selection.\n");
                break;
            }
        }
    }
    else
    {
        printf("Input error.\n");
    }

    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays a submenu for deleting student records and user selections.
//Inputs  : None
//Outputs : Presents delete options and processes user input for deletion.
//Return  : Returns true after handling the delete submenu operations.
//*****************************************************************************
static bool menuDeleteStudent(void) 
{
    uint32 ulSubChoice = 0U; 

    printf("\n--- DELETE MENU ---");
    printf("\n1. Delete by Name");
    printf("\n2. Delete by Roll Number");
    printf("\n3. Delete All Records");
    printf("\n0. Back");
    printf("\nSelection: ");

    if (scanf("%lu", &ulSubChoice) == 1U) 
    {
        switch (ulSubChoice) 
        {
            case 1U:
            {
                (void)menuDeleteByName();
                break;
            }
            case 2U:
            {
                (void)menuDeleteByRoll();
                break;
            }
            case 3U:
            {
                (void)menuDeleteAll();
                break;
            }

            default:
            {
                printf("Invalid selection.\n");
                break;
            }
        }
    }
    else
    {
        printf("Input error. Operation aborted.\n");
    }

    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Clears the input buffer to prevent residual data.
//Inputs  : None
//Outputs : Clears the input buffer.
//Return  : Returns true after clearing the input buffer.
//*****************************************************************************
static bool menuListSearchByName(void) 
{
    uint8 aucSearchName[NAME_LENGTH] = {0U};
    uint32 ulTotal = 0U;
    const student* pstDb = studentGetDatabasePtr();
    bool blFound = FALSE;

    (void)studentGetCount(&ulTotal);

    printf("Enter Name: ");
    if (scanf("%49s", (char*)aucSearchName) == 1)
    {
        if (pstDb != (void*)0)
        {
            for (uint32 i = 0U; i < ulTotal; i++)
            {
                if (strncmp((const char*)pstDb[i].name, 
                                 (const char*)aucSearchName, NAME_LENGTH) == 0) 
                {
                    printf("Found: Roll %lu Rank %lu\n", pstDb[i].rollNumber,
                                                                pstDb[i].rank);
                    blFound = TRUE;
                }
            }
        }
    }

    if (blFound == FALSE)
    {
        printf("Record not found.\n");
    }

    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Sorts the student database by name in ascending order.
//Inputs  : None
//Outputs : Sorts the student database and prints a confirmation message.
//Return  : Returns true after sorting the database.
//*****************************************************************************
static bool menuListSortByName(void) 
{
    uint32 ulN = 0U;
    student* pstDb = studentGetDatabasePtr();
    (void)studentGetCount(&ulN);

    if ((pstDb != (void*)0) && (ulN > 1U))
    {
        for (uint32 i = 0U; i < (ulN - 1U); i++)
        {
            for (uint32 j = 0U; j < (ulN - i - 1U); j++)
            {
               if (strncmp((const char*)pstDb[j].name,
                (const char*)pstDb[j + 1U].name, (size_t)NAME_LENGTH) > 0)
                {
                    student stTemp = pstDb[j];
                    pstDb[j] = pstDb[j + 1U];
                    pstDb[j + 1U] = stTemp;
                }
            }
        }
        printf("Database sorted by name.\n");
    }
    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Sorts the student database by roll number in ascending order.
//Inputs  : None
//Outputs : Sorts the student database and prints a confirmation message.
//Return  : Returns true after sorting the database.
//*****************************************************************************
static bool menuListSortByRoll(void) 
{
    uint32 ulN = 0U;
    student* pstDb = studentGetDatabasePtr();
    (void)studentGetCount(&ulN);

    if ((pstDb != (void*)0) && (ulN > 1U))
    {
        for (uint32 i = 0U; i < (ulN - 1U); i++)
        {
            for (uint32 j = 0U; j < (ulN - i - 1U); j++)
            {
                if (pstDb[j].rollNumber > pstDb[j + 1U].rollNumber)
                {
                    student stTemp = pstDb[j];
                    pstDb[j] = pstDb[j + 1U];
                    pstDb[j + 1U] = stTemp;
                }
            }
        }
        printf("Database sorted by roll number.\n");
    }
    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Sorts the student database by rank in ascending order.
//Inputs  : None
//Outputs : Sorts the student database and prints a confirmation message.
//Return  : Returns true after sorting the database.
//*****************************************************************************
static bool menuListSortByRank(void) 
{
    uint32 ulN = 0U;
    student* pstDb = studentGetDatabasePtr();
    (void)studentGetCount(&ulN);

    if ((pstDb != (void*)0) && (ulN > 1U))
    {
        for (uint32 i = 0U; i < (ulN - 1U); i++)
        {
            for (uint32 j = 0U; j < (ulN - i - 1U); j++)
            {
                if (pstDb[j].rank > pstDb[j + 1U].rank)
                {
                    student stTemp = pstDb[j];
                    pstDb[j] = pstDb[j + 1U];
                    pstDb[j + 1U] = stTemp;
                }
            }
        }
        printf("Database sorted by rank.\n");
    }
    return TRUE;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays a submenu for deleting student records and user selections.
//Inputs  : None
//Outputs : Presents delete options and processes user input for deletion.
//Return  : Returns true after handling the delete by name operation.
//*****************************************************************************
static bool menuDeleteByName(void)
{
    uint8 aucName[NAME_LENGTH] = {0U};
    bool blStatus = FALSE;

    printf("Enter Name to Delete: ");
    
    if (scanf("%49s", (char*)aucName) == 1)
    {
        blStatus = studentDeleteByName(aucName);

        if (blStatus == TRUE)
        {
            printf("Record deleted successfully.\n");
        }
        else
        {
            printf("Error: Student name not found.\n");
        }
    }
    else
    {
        printf("Input Error.\n");
        blStatus = FALSE;
    }

    return blStatus;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays a submenu for deleting student records by roll number.
//Inputs  : None
//Outputs : Prompts for roll number and processes deletion based on user input.
//Return  : Returns true after handling the delete by roll number operation.
//*****************************************************************************
static bool menuDeleteByRoll(void)
{
    uint32 ulRoll = 0U; 
    bool blStatus = FALSE; 

    printf("Enter Roll Number to Delete: ");

    if (scanf("%lu", &ulRoll) == 1)
    {
        blStatus = studentDeleteByRoll(ulRoll);

        if (blStatus == TRUE)
        {
            printf("Record deleted successfully.\n");
        }
        else
        {
            printf("Error: Roll number not found.\n");
        }
    }
    
    /* FIX: Return blStatus instead of TRUE. 
       This ensures the variable is "read," satisfying the analyzer. */
    return blStatus; 
}
//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays a submenu for deleting all student records and user.
//Inputs  : None
//Outputs : Prompts for confirmation and processes deletion of all records.
//Return  : Returns true after handling the delete all operation.
//*****************************************************************************
static bool menuDeleteAll(void) 
{
    uint32 ulConfirm = 0U; 

    if (scanf("%lu", &ulConfirm) == 1U)
    {
        if (ulConfirm == 1U)
        {
            (void)studentDeleteAll();
            printf("Database cleared.\n");
        }
        else
        {
            printf("Deletion cancelled.\n");
        }
    }
    else
    {
        printf("Invalid input.\n");
    }

    return TRUE;
}

