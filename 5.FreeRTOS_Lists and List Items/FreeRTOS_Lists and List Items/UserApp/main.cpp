#include "common_inc.h"
/* Thread Definitions -----------------------------------------------------*/
List_t  TestList;            /*列表*/
ListItem_t TestListItem1;    /*列表项1*/
ListItem_t TestListItem2;    /*列表项2*/
ListItem_t TestListItem3;    /*列表项3*/


osThreadId_t Task1Handle;
void Task1(void *argument)
{
   
    for (;;)
    {
    
      LED0_TOGGLE();
      vTaskDelay(500);
             
    }
}

osThreadId_t Task2Handle;
void task2(void *argument)
{
    vListInitialise(&TestList); /*初始化列表*/
    vListInitialiseItem(&TestListItem1); /*初始化列表项1*/
    vListInitialiseItem(&TestListItem2); /*初始化列表项2*/
    vListInitialiseItem(&TestListItem3); /*初始化列表项3*/
    TestListItem1.xItemValue = 40; /*设置列表项1的值为40*/
    TestListItem2.xItemValue = 60; /*设置列表项2的值为60*/
    TestListItem3.xItemValue = 50; /*设置列表项3的值为50*/
    /* 第二步：打印列表和其他列表项的地址 */
    printf("\r\n/**************第二步：打印列表和列表项的地址**************/\r\n");
    printf("项目\t\t\t地址\r\n");
    printf("TestList\t\%p\t\r\n", &TestList);
    printf("TestList->pxIndex\t%p\t\r\n", TestList.pxIndex);
    printf("TestList->xListEnd\t%p\t\r\n", (&TestList.xListEnd));
    printf("ListItem1\t\t%p\t\r\n", &TestListItem1);
    printf("ListItem2\t\t%p\t\r\n", &TestListItem2);
    printf("ListItem3\t\t%p\t\r\n", &TestListItem3);
    printf("\r\n/**************************结束***************************/\r\n");
    
     printf("\r\n/*****************第三步：列表项1插入列表******************/\r\n");
    vListInsert((List_t*    )&TestList,         /* 列表 */
                (ListItem_t*)&TestListItem1);       /* 列表项 */
    printf("项目\t\t\t\t地址\r\n");
    printf("TestList->xListEnd->pxNext\t%p\r\n", (TestList.xListEnd.pxNext));
    printf("ListItem1->pxNext\t\t%p\r\n", (TestListItem1.pxNext));
    printf("TestList->xListEnd->pxPrevious\t%p\r\n", (TestList.xListEnd.pxPrevious));
    printf("ListItem1->pxPrevious\t\t%p\r\n", (TestListItem1.pxPrevious));
    printf("/**************************结束***************************/\r\n");

    printf("\r\n/*****************第四步：列表项2插入列表******************/\r\n");
    vListInsert((List_t*    )&TestList,         /* 列表 */
                (ListItem_t*)&TestListItem2);       /* 列表项 */
    printf("项目\t\t\t\t地址\r\n");
    printf("TestList->xListEnd->pxNext\t%p\r\n", (TestList.xListEnd.pxNext));
    printf("ListItem1->pxNext\t\t%p\r\n", (TestListItem1.pxNext));
    printf("ListItem2->pxNext\t\t%p\r\n", (TestListItem2.pxNext));
    printf("TestList->xListEnd->pxPrevious\t%p\r\n", (TestList.xListEnd.pxPrevious));
    printf("ListItem1->pxPrevious\t\t%p\r\n", (TestListItem1.pxPrevious));
    printf("ListItem2->pxPrevious\t\t%p\r\n", (TestListItem2.pxPrevious));
    printf("/**************************结束***************************/\r\n");

     /* 第五步：列表项3插入列表 */
    printf("\r\n/*****************第五步：列表项3插入列表******************/\r\n");
    vListInsert((List_t*    )&TestList,         /* 列表 */
                (ListItem_t*)&TestListItem3);       /* 列表项 */
    printf("项目\t\t\t\t地址\r\n");
    printf("TestList->xListEnd->pxNext\t0x%p\r\n", (TestList.xListEnd.pxNext));
    printf("ListItem1->pxNext\t\t%p\r\n", (TestListItem1.pxNext));
    printf("ListItem2->pxNext\t\t%p\r\n", (TestListItem2.pxNext));
    printf("ListItem3->pxNext\t\t%p\r\n", (TestListItem3.pxNext));
    printf("TestList->xListEnd->pxPrevious\t%p\r\n", (TestList.xListEnd.pxPrevious));
    printf("ListItem1->pxPrevious\t\t%p\r\n", (TestListItem1.pxPrevious));
    printf("ListItem2->pxPrevious\t\t%p\r\n", (TestListItem2.pxPrevious));
    printf("ListItem3->pxPrevious\t\t%p\r\n", (TestListItem3.pxPrevious));
    printf("/**************************结束***************************/\r\n");

     /* 第六步：移除列表项2 */
    printf("\r\n/*******************第六步：移除列表项2********************/\r\n");
    uxListRemove((ListItem_t*   )&TestListItem2);   /* 移除列表项 */
    printf("项目\t\t\t\t地址\r\n");
    printf("TestList->xListEnd->pxNext\t%p\r\n", (TestList.xListEnd.pxNext));
    printf("ListItem1->pxNext\t\t%p\r\n", (TestListItem1.pxNext));
    printf("ListItem3->pxNext\t\t%p\r\n", (TestListItem3.pxNext));
    printf("TestList->xListEnd->pxPrevious\t%p\r\n", (TestList.xListEnd.pxPrevious));
    printf("ListItem1->pxPrevious\t\t%p\r\n", (TestListItem1.pxPrevious));
    printf("ListItem3->pxPrevious\t\t%p\r\n", (TestListItem3.pxPrevious));
    printf("/**************************结束***************************/\r\n");

     /* 第七步：列表末尾添加列表项2 */
    printf("\r\n/****************第七步：列表末尾添加列表项2****************/\r\n");
    TestList.pxIndex = &TestListItem1;
    vListInsertEnd((List_t*     )&TestList,     /* 列表 */
                   (ListItem_t* )&TestListItem2);   /* 列表项 */
    printf("项目\t\t\t\t地址\r\n");
    printf("TestList->pxIndex\t\t%p\r\n", TestList.pxIndex);
    printf("TestList->xListEnd->pxNext\t%p\r\n", (TestList.xListEnd.pxNext));
    printf("TestListItem1->pxNext\t\t%p\r\n", (TestListItem1.pxNext));
    printf("TestListItem2->pxNext\t\t%p\r\n", (TestListItem2.pxNext));
    printf("TestListItem3->pxNext\t\t%p\r\n", (TestListItem3.pxNext));
    printf("TestList->xListEnd->pxPrevious\t%p\r\n", (TestList.xListEnd.pxPrevious));
    printf("TestListItem1->pxPrevious\t\t%p\r\n", (TestListItem1.pxPrevious));
    printf("TestListItem2->pxPrevious\t\t%p\r\n", (TestListItem2.pxPrevious));
    printf("TestListItem3->pxPrevious\t\t%p\r\n", (TestListItem3.pxPrevious));
    printf("/************************实验结束***************************/\r\n");
    for (;;)
    {
       vTaskDelay(1000);      
    }
}


/* Default Entry -------------------------------------------------------*/
void Main(void)
{
   const osThreadAttr_t Task1_attributes = {
        .name = "Task1",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal1,
    };
    Task1Handle = osThreadNew(Task1, NULL, &Task1_attributes);

    const osThreadAttr_t Task2_attributes = {
        .name = "Task2",
        .stack_size = 128 * 4,
        .priority = (osPriority_t) osPriorityNormal2,
    };
    Task2Handle = osThreadNew(task2, NULL, &Task2_attributes);
 
}
