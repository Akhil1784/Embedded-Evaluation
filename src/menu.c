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

//***************************** Type Definitions ******************************
typedef enum {
    LIST_BACK      = 0U,
    LIST_SEARCH    = 1U,
    LIST_SORT_NAME = 2U,
    LIST_SORT_ROLL = 3U,
    LIST_SORT_RANK = 4U
} ListOption_t;

typedef enum 
{
    MAIN_MENU_EXIT     = 0U,
    MAIN_MENU_OVERVIEW = 1U,
    MAIN_MENU_ADD      = 2U,
    MAIN_MENU_LIST     = 3U,
    MAIN_MENU_DELETE   = 4U
} MainMenuOption_t;

#define SCAN_SUCCESS_COUNT         (1U)
#define DB_START_INDEX             (0U)
#define DB_INCREMENT               (1U)
#define DB_EMPTY_COUNT             (0U)
#define SCAN_SUCCESS               (1U)
#define SCAN_SUCCESS_COUNT         (1U)
#define NAME_STR_FORMAT            "%31s" 
#define ADDR_STR_FORMAT            "%99s" 
#define DELETE_EXIT                (0U)
#define DELETE_BY_NAME             (1U)
#define DELETE_BY_ROLL             (2U)
#define DELETE_ALL                 (3U)
#define SCAN_SUCCESS_STUDENT_DATA  (2U)
#define SCAN_SUCCESS_MARK          (1U)
#define INDEX_OFFSET               (1U)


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
    uint32 ulChoice = 0U;     
    bool bContinue = TRUE;

    printf("\n1.Overview 2.Add 3.List 4.Delete 0.Exit: ");

    if (scanf("%lu", &ulChoice) == SCAN_SUCCESS_COUNT)
    {
        switch ((MainMenuOption_t)ulChoice) 
        {
            case MAIN_MENU_EXIT:
            {
                bContinue = FALSE;
                break;
            }

            case MAIN_MENU_OVERVIEW:
            case MAIN_MENU_ADD:
            case MAIN_MENU_LIST:
            case MAIN_MENU_DELETE:
            {
                bool bStatus = mainMenuTable[ulChoice - 1U]();
                if (bStatus == FALSE)
                {
                    printf("Operation failed or was cancelled.\n");
                }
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
//Outputs : Prints individual student details and system-wide averages.
//Return  : Returns true after displaying the overview.
//*****************************************************************************

static bool menuStudentOverview(void)
{
    uint32 ulCount = DB_EMPTY_COUNT;
    uint8 aucAvgMarks[SUBJECT_COUNT] = {0U}; 

    student* pstDb = studentGetDatabasePtr(); 
    bool blStatus = FALSE;
    bool blCountRetrieved;
    bool blAvgsRetrieved;

    blCountRetrieved = studentGetCount(&ulCount);
    blAvgsRetrieved  = studentGetAvgMarksOfSubjects(aucAvgMarks);

    if (blCountRetrieved == TRUE)
    {
        printf("\n--- SYSTEM OVERVIEW ---");
        printf("\nTotal Students registered: %lu", (unsigned long)ulCount);
        
        if ((pstDb != NULL) && (ulCount > DB_EMPTY_COUNT))
        {
            printf("\n\nDetailed Student Records:");
            printf("\n%-15s | %-10s | %-5s", "Name", "Roll No", "Rank");
            printf("\n-------------------------------------------");
            
            for (uint32 i = DB_START_INDEX; i < ulCount; i++)
            {
                printf("\n%-15s | %-10lu | %-5lu", 
                       pstDb[i].name, 
                       (unsigned long)pstDb[i].rollNumber, 
                       (unsigned long)pstDb[i].rank);
            }
        }
        else
        {
            printf("\nNo student records found.");
        }

        if (blAvgsRetrieved == TRUE)
        {
            printf("\n\nSubject-wise System Averages:");
            for (uint32 i = DB_START_INDEX; i < SUBJECT_COUNT; i++)
            {
                printf("\nSubject %lu Average: %u", 
                       (unsigned long)i + DB_INCREMENT, 
                       aucAvgMarks[i]);
            }
        }
        
        printf("\n-----------------------\n");
        
        blStatus = TRUE;
    }
    else
    {
        printf("\nError: Failed to access student count from database.\n");
        blStatus = FALSE;
    }

    return blStatus; 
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

   if (scanf(NAME_STR_FORMAT " %lu", (char*)stNew.name, &stNew.rollNumber) 
                                           == SCAN_SUCCESS_STUDENT_DATA)
    {

        bool blInputOk = TRUE;
        
        printf("\nEnter marks for each subject:\n"); 
        
        for (uint32 i = DB_START_INDEX; i < SUBJECT_COUNT; i++) 
        {
            printf("Mark %lu: ", (unsigned long)(i + INDEX_OFFSET));
            if (scanf("%lu", &stNew.marks[i]) != SCAN_SUCCESS_MARK)
            {
                blInputOk = FALSE;
                break; 
            }
        }

        if (blInputOk == TRUE)
        {
            if (studentCalcSum(&stNew, &ulSum) == TRUE)
            {
                (void)studentCalcAverage(&stNew, &fAvg);
                (void)studentCalcGrades(&stNew, (uint8*)0);
                blStatus = studentAdd(&stNew);
            }
        }
    }
    else 
    {
        printf("Invalid Input.\n");
    }

    return blStatus; 
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Displays current database and provides sorting/search options. 
//Inputs  : None
//Outputs : Lists students and processes sub-menu selections.
//Return  : Returns true after handling the list submenu operations.
//*****************************************************************************

static bool menuListStudent(void) 
{
    uint32 ulSubChoice = 0U; 
    uint32 ulCount = DB_EMPTY_COUNT;
    bool blStatus = TRUE; 

    student* pstDb = studentGetDatabasePtr();

    if (studentGetCount(&ulCount) == TRUE)
    {
        printf("\n--- CURRENT STUDENT LIST ---");
        if ((pstDb != NULL) && (ulCount > DB_EMPTY_COUNT))
        {
            printf("\n%-15s | %-10s | %-5s", "Name", "Roll No", "Rank");
            printf("\n-------------------------------------------");
            for (uint32 i = DB_START_INDEX; i < ulCount; i++)
            {
                printf("\n%-15s | %-10lu | %-5lu", 
                       pstDb[i].name, 
                       (unsigned long)pstDb[i].rollNumber, 
                       (unsigned long)pstDb[i].rank);
            }
        }
        else
        {
            printf("\nDatabase is currently empty.");
        }
        printf("\n-------------------------------------------");
    }

    printf("\n\n--- LISTING OPTIONS ---");
    printf("\n1. Search by Name");
    printf("\n2. Sort by Name");
    printf("\n3. Sort by Roll Number");
    printf("\n4. Sort by Rank");
    printf("\n0. Back");
    printf("\nSelection: ");

    if (scanf("%lu", &ulSubChoice) == SCAN_SUCCESS_COUNT) 
    {
        switch ((ListOption_t)ulSubChoice) 
        {
            case LIST_SEARCH:
            {
                blStatus = menuListSearchByName();
                break;
            }
            case LIST_SORT_NAME:
            {
                blStatus = menuListSortByName();
                break;
            }
            case LIST_SORT_ROLL:
            {
                blStatus = menuListSortByRoll();
                break;
            }
            case LIST_SORT_RANK:
            {
                blStatus = menuListSortByRank();
                break;
            }
            case LIST_BACK:
            {
                blStatus = TRUE; 
                break;
            }
            default:
            {
                printf("Invalid selection.\n");
                blStatus = FALSE; 
                break;
            }
        }
    }
    else
    {
        printf("Input error.\n");
        blStatus = FALSE;
    }

    return blStatus; 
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
    uint32 ulCount = DB_EMPTY_COUNT;
    bool blStatus = TRUE; 

    student* pstDb = studentGetDatabasePtr();

    if (studentGetCount(&ulCount) == TRUE)
    {
        printf("\n--- CURRENT DATABASE (For Deletion Reference) ---");
        if ((pstDb != (void*)0) && (ulCount > DB_EMPTY_COUNT))
        {
            printf("\n%-15s | %-10s", "Name", "Roll No");
            printf("\n-------------------------------");
            for (uint32 i = DB_START_INDEX; i < ulCount; i++)
            {
                printf("\n%-15s | %-10lu", pstDb[i].name, 
                                           (unsigned long)pstDb[i].rollNumber);
            }
        }
        else
        {
            printf("\nDatabase is empty.");
        }
        printf("\n-------------------------------------------------");
    }

    printf("\n\n--- DELETE MENU ---");
    printf("\n1. Delete by Name");
    printf("\n2. Delete by Roll Number");
    printf("\n3. Delete All Records");
    printf("\n0. Back");
    printf("\nSelection: ");

    if (scanf("%lu", &ulSubChoice) == SCAN_SUCCESS_COUNT) 
    {
        switch (ulSubChoice) 
        {
            case DELETE_BY_NAME:
            {
                blStatus = menuDeleteByName();
                break;
            }
            case DELETE_BY_ROLL:
            {
                blStatus = menuDeleteByRoll();
                break;
            }
            case DELETE_ALL:
            {
                blStatus = menuDeleteAll();
                break;
            }
            case DELETE_EXIT:
            {
                blStatus = TRUE;
                break;
            }
            default:
            {
                printf("Invalid selection.\n");
                blStatus = FALSE;
                break;
            }
        }
    }
    else
    {
        printf("Input error.\n");
        blStatus = FALSE;
    }

    return blStatus; 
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
    bool blFound = FALSE;
    bool blStatus = FALSE;

    const student* pstDb = studentGetDatabasePtr();

    if (studentGetCount(&ulTotal) == TRUE)
    {
        printf("Enter Name to Search: ");
        
        if (scanf(NAME_STR_FORMAT, (char*)aucSearchName) == SCAN_SUCCESS)
        {
            if (pstDb != (void*)0)
            {
                for (uint32 i = DB_START_INDEX; i < ulTotal; i++)
                {
                    if (strncmp((const char*)pstDb[i].name, 
                                (const char*)aucSearchName, NAME_LENGTH) == 0) 
                    {
                        printf("\n--- STUDENT RECORD FOUND ---");
                        printf("\nName       : %s", pstDb[i].name);
                        printf("\nRoll No    : %lu", (unsigned long)pstDb[i].rollNumber);
                        printf("\nRank       : %lu", (unsigned long)pstDb[i].rank);
                        
                        printf("\nMarks      : ");
                        for (uint32 j = DB_START_INDEX; j < SUBJECT_COUNT; j++)
                        {
                            printf("%lu ", pstDb[i].marks[j]);
                        }
                        
                        printf("\nTotal Sum  : %lu", (unsigned long)pstDb[i].totalSum);
                        printf("\nAverage    : %.2f", pstDb[i].average);
                        
                        printf("\nGrades     : ");
                        for (uint32 k = DB_START_INDEX; k < SUBJECT_COUNT; k++)
                        {
                            printf("%c ", (char)pstDb[i].grades[k]);
                        }
                        printf("\n----------------------------\n");
                        
                        blFound = TRUE;
                    }
                }
                blStatus = TRUE; 
            }
        }
    }

    if (blFound == FALSE)
    {
        printf("Record not found.\n");
    }

    return blStatus; 
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Sorts the student database by name in ascending order.
//Inputs  : None
//Outputs : Sorts the student database and prints a confirmation message.
//Return  : Returns true after sorting the database.
//*****************************************************************************

static bool menuListSortByName(void) 
{
    uint32 ulN = DB_EMPTY_COUNT;
    bool blStatus = FALSE;

    student* pstDb = studentGetDatabasePtr();
    
    if (studentGetCount(&ulN) == TRUE)
    {
        if ((pstDb != (void*)0) && (ulN > DB_EMPTY_COUNT))
        {
            for (uint32 i = DB_START_INDEX; i < (ulN - DB_INCREMENT); i++)
            {
                for (uint32 j = DB_START_INDEX; j < (ulN - i - DB_INCREMENT); j++)
                {
                    if (strncmp((const char*)pstDb[j].name, 
                                (const char*)pstDb[j + DB_INCREMENT].name, 
                                (size_t)NAME_LENGTH) > 0)
                    {
                        student stTemp = pstDb[j];
                        pstDb[j] = pstDb[j + DB_INCREMENT];
                        pstDb[j + DB_INCREMENT] = stTemp;
                    }
                }
            }

            printf("\n--- Students Sorted by Name ---");
            printf("\n%-15s | %-10s | %-5s", "Name", "Roll No", "Rank");
            printf("\n-------------------------------------------");
            for (uint32 k = DB_START_INDEX; k < ulN; k++)
            {
                printf("\n%-15s | %-10lu | %-5lu", 
                       pstDb[k].name, 
                       (unsigned long)pstDb[k].rollNumber, 
                       (unsigned long)pstDb[k].rank);
            }
            printf("\n-------------------------------------------\n");
            
            blStatus = TRUE;
        }
        else
        {
            printf("\nError: No records available to sort.\n");
            blStatus = FALSE;
        }
    }

    return blStatus; 
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Sorts the student database by roll number in ascending order.
//Inputs  : None
//Outputs : Sorts the student database and prints a confirmation message.
//Return  : Returns true after sorting the database.
//*****************************************************************************

static bool menuListSortByRoll(void) 
{
    uint32 ulN = DB_EMPTY_COUNT;
    bool blStatus = FALSE;

    student* pstDb = studentGetDatabasePtr();
    
    if (studentGetCount(&ulN) == TRUE)
    {
        if ((pstDb != (void*)0) && (ulN > DB_EMPTY_COUNT))
        {
            for (uint32 i = DB_START_INDEX; i < (ulN - DB_INCREMENT); i++)
            {
                for (uint32 j = DB_START_INDEX; j < (ulN - i - DB_INCREMENT); j++)
                {
                    if (pstDb[j].rollNumber > pstDb[j + DB_INCREMENT].rollNumber)
                    {
                        student stTemp = pstDb[j];
                        pstDb[j] = pstDb[j + DB_INCREMENT];
                        pstDb[j + DB_INCREMENT] = stTemp;
                    }
                }
            }

            printf("\n--- Students Sorted by Roll Number ---");
            printf("\n%-10s | %-15s | %-5s", "Roll No", "Name", "Rank");
            printf("\n-------------------------------------------");
            for (uint32 k = DB_START_INDEX; k < ulN; k++)
            {
                printf("\n%-10lu | %-15s | %-5lu", 
                       (unsigned long)pstDb[k].rollNumber, 
                       pstDb[k].name, 
                       (unsigned long)pstDb[k].rank);
            }
            printf("\n-------------------------------------------\n");
            
            blStatus = TRUE;
        }
        else
        {
            printf("\nError: Database is empty. Cannot sort.\n");
            blStatus = FALSE;
        }
    }

    return blStatus;
}

//******************************.FUNCTION_HEADER.******************************
//Purpose : Sorts the student database by rank in ascending order.
//Inputs  : None
//Outputs : Sorts the student database and prints a confirmation message.
//Return  : Returns true after sorting the database.
//*****************************************************************************

static bool menuListSortByRank(void) 
{
    uint32 ulN = DB_EMPTY_COUNT;
    bool blStatus = FALSE;

    student* pstDb = studentGetDatabasePtr();
    
    if (studentGetCount(&ulN) == TRUE)
    {
        if ((pstDb != (void*)0) && (ulN > DB_EMPTY_COUNT))
        {
            for (uint32 i = DB_START_INDEX; i < (ulN - DB_INCREMENT); i++)
            {
                for (uint32 j = DB_START_INDEX; j < (ulN - i - DB_INCREMENT); j++)
                {
                    if (pstDb[j].rank > pstDb[j + DB_INCREMENT].rank)
                    {
                        student stTemp = pstDb[j];
                        pstDb[j] = pstDb[j + DB_INCREMENT];
                        pstDb[j + DB_INCREMENT] = stTemp;
                    }
                }
            }

            printf("\n--- Students Sorted by Rank ---");
            printf("\n%-5s | %-15s | %-10s", "Rank", "Name", "Roll No");
            printf("\n------------------------------------");
            for (uint32 k = DB_START_INDEX; k < ulN; k++)
            {
                printf("\n%-5lu | %-15s | %-10lu", 
                       (unsigned long)pstDb[k].rank, 
                       pstDb[k].name, 
                       (unsigned long)pstDb[k].rollNumber);
            }
            blStatus = TRUE;
        }
    }

    return blStatus;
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
    
   if (scanf(NAME_STR_FORMAT, (char*)aucName) == SCAN_SUCCESS)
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

    if (scanf("%lu", &ulRoll) == SCAN_SUCCESS)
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
    else
    {
        printf("Input error.\n");
    }
    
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
    bool blStatus = FALSE; 

    printf("Are you sure you want to delete all? (1 for Yes, 0 for No): ");

    if (scanf("%lu", &ulConfirm) == 1U)
    {
        if (ulConfirm == 1U)
        {
            blStatus = studentDeleteAll();
            
            if (blStatus == TRUE)
            {
                printf("Database cleared successfully.\n");
            }
            else
            {
                printf("Error: Failed to clear database.\n");
            }
        }
        else
        {
            printf("Deletion cancelled by user.\n");
            blStatus = FALSE;
        }
    }
    else
    {
        printf("Invalid input. Operation aborted.\n");
        blStatus = FALSE;
    }

    return blStatus; 
}

