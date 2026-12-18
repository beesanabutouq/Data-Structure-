#include <stdio.h>
#include <stdlib.h>
#define TABLE_SIZE 101
//beesan azmi
//1230819
//sec 1
typedef struct Course  // linked list to resarving the courses that the student take it
{
    char course_Code[20];
    char course_Title[50];
    int credit_Hours;
    char semester[20];
    struct Course* next;
} Course;

typedef struct AVLnode // the implementation of AVL tree
{
    char studentName[50];
    int studentID;// the main key to determine with the tree& balance
    char major[50];
    Course* courses;
    struct AVLnode* Left;
    struct AVLnode* Right;
    int Height; //Balance information
} AVLnode;
typedef AVLnode* AVLnodePtr;

typedef enum
{
    EMPTY,
    OCCUPIED,
    DELETED

} Status;
typedef struct  // the struct of hashing
{
    char name[100];  //key
    int id;
    char major[100];
    Course* courses;
    Status status;
} HashEntry;
void freeCourseList(Course* head)
{
    Course* temp;
    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

Course* CreateCourse(char* code, char* title, int hours, char* semester){
    Course* course = (Course*)malloc(sizeof(Course));
    if (course == NULL)
        return NULL;

    strcpy(course->course_Code, code);
    strcpy(course->course_Title, title);
    course->credit_Hours = hours;
    strcpy(course->semester, semester);
    course->next = NULL;

    return course;
}
void InsertCourse(AVLnodePtr student, char* course_Code, char* course_Title, int credit_Hours, char* semester)
{
    if (student == NULL)
        return;
    Course* newCourse = malloc(sizeof(Course));
    if (!newCourse)
    {
        printf("it's not a new course !\n");
        return;
    }
    //to initialize the courses information
    strcpy(newCourse->course_Code, course_Code);
    strcpy(newCourse->course_Title, course_Title);
    newCourse->credit_Hours = credit_Hours;
    strcpy(newCourse->semester, semester);
    newCourse->next = NULL;
    if (student->courses == NULL)
    {
        student->courses = newCourse;
    }
    else // to add the new course to the list of courses
    {
        Course* ptr = student->courses;
        while (ptr->next != NULL)
        {
            ptr = ptr->next;
        }
        ptr->next = newCourse;
    }

}


AVLnodePtr MakeEmpty( AVLnodePtr T ){ // to initialize the tree by make the node null
    if( T != NULL )
    {
        MakeEmpty( T->Left );
        MakeEmpty( T->Right );
        free( T );
    }
    return NULL;
}

AVLnodePtr  Find( int student_id, AVLnodePtr  T )  // to find any node from the tree
{
    if( T == NULL )
        return NULL;
    if( student_id < T->studentID )
        return Find( student_id, T->Left );
    else if( student_id > T->studentID )
        return Find( student_id, T->Right );
    else
        return T;
}

AVLnodePtr  FindMin( AVLnodePtr  T ) // to find the minimum node
{
    if( T == NULL )
        return NULL;
    else if( T->Left == NULL )
        return T;
    else
        return FindMin( T->Left );
}

AVLnodePtr  FindMax( AVLnodePtr  T ) // to find the maximum node in the tree
{
    if( T != NULL )
        while( T->Right != NULL )
            T = T->Right;

    return T;
}

int Height( AVLnodePtr  P ) // to find the height value stored in the given node
{
    if( P == NULL )
        return -1;
    else
        return P->Height;
}

int Max( int Lhs, int Rhs ) // to find the maximum of two integer values
{
    return Lhs > Rhs ? Lhs : Rhs;
}

AVLnodePtr  SingleRotateWithLeft( AVLnodePtr  K2 )  // make left rotation whan the left side is longer than the right one
{

    AVLnodePtr  K1;
    K1 = K2->Left;
    K2->Left = K1->Right;// make the main rote right to the left of him
    K1->Right = K2;

    K2->Height = Max( Height( K2->Left ), Height( K2->Right ) ) + 1;// +1 to the hight becose it become left or right to the new rote
    K1->Height = Max( Height( K1->Left ), K2->Height ) + 1;

    return K1;// return the new main rote of the tree
}

AVLnodePtr  SingleRotateWithRight( AVLnodePtr  K1 ) // to make to right rotation when the right longer than the left side
{
    AVLnodePtr  K2;
//  to make the right left of the rote
    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max( Height( K1->Left ), Height( K1->Right ) ) + 1;
    K2->Height = Max( Height( K2->Right ), K1->Height ) + 1;

    return K2; // the new rote
}

AVLnodePtr  DoubleRotateWithLeft( AVLnodePtr  K3 ) // when the balance be wrong on the left but the adding on the right of the left
{
    K3->Left = SingleRotateWithRight( K3->Left );// single rotate right then single rotate left
    return SingleRotateWithLeft( K3 );
}

AVLnodePtr  DoubleRotateWithRight( AVLnodePtr  K1 ) //when the wrong on the balance be on the right but the adding on the left of the right
{
    K1->Right = SingleRotateWithLeft( K1->Right );// single rotate left then right
    return SingleRotateWithRight( K1 );
}

AVLnodePtr Insert(char* studentName, int studentID, char* major,Course* courses, AVLnodePtr T){
    if (T == NULL)
    {
        T = malloc(sizeof(AVLnode));
        if (T == NULL)
            return NULL;

        strcpy(T->studentName, studentName);
        strcpy(T->major, major);
        T->studentID = studentID;
        T->courses = courses;
        T->Left = T->Right = NULL;
        T->Height = 0;
    }
    else if (studentID < T->studentID)
    {
        T->Left = Insert(studentName, studentID, major, courses, T->Left);

        if (Height(T->Left) - Height(T->Right) == 2)
        {
            if (studentID < T->Left->studentID)
                T = SingleRotateWithLeft(T);
            else
                T = DoubleRotateWithLeft(T);
        }
    }
    else if (studentID > T->studentID)
    {
        T->Right = Insert(studentName, studentID, major, courses, T->Right);

        if (Height(T->Right) - Height(T->Left) == 2)
        {
            if (studentID > T->Right->studentID)
                T = SingleRotateWithRight(T);
            else
                T = DoubleRotateWithRight(T);
        }
    }
    else
    {
        Course* c = courses;
        while (c != NULL)
        {
            InsertCourse(T, c->course_Code, c->course_Title,
                         c->credit_Hours, c->semester);
            c = c->next;
        }
        freeCourseList(courses);
        return T;
    }

    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
    return T;
}
void PrintInOrder( AVLnodePtr  t) // printing the tree in order
{
    if (t != NULL)
    {
        PrintInOrder(t->Left);// to print the left node
        printf("Student Name: %s\n", t->studentName);// to print the rote node
        printf("Student ID: %d\n", t->studentID);
        printf("Major: %s\n", t->major);
        Course* c = t->courses;
        while (c != NULL)
        {
            printf("  Course Code: %s\n", c->course_Code);
            printf("  Course Title: %s\n", c->course_Title);
            printf("  Credit Hours: %d\n", c->credit_Hours);
            printf("  Semester: %s\n", c->semester);
            c = c->next;
        }
        printf("\n");

        PrintInOrder(t->Right);// to print the right node
    }

}

AVLnodePtr  read_file(AVLnodePtr tree) //function to reading the student data from reg file
{
    FILE *student=fopen("reg.txt","r");
    if(student == NULL)
    {
        printf("the file is empty try again!>>>\n");
    }
    char my_student[200];//resarving all data from the same line
    while(fgets(my_student,sizeof(my_student),student)) //saving each information in the corect type
    {
        char name[50], major[50];
        char courseCode[50], courseTitle[50], semester[50];
        int id, creditHours;
        char *my_student_information;

        my_student_information= strtok(my_student, "#");
        strcpy(name,my_student_information);

        my_student_information=strtok(NULL,"#");
        id=atoi(my_student_information);// doing casting from string to int

        my_student_information= strtok(NULL, "#");
        strcpy(major,my_student_information);

        my_student_information= strtok(NULL, "#");
        strcpy(courseCode,my_student_information);

        my_student_information= strtok(NULL, "#");
        strcpy(courseTitle,my_student_information);

        my_student_information= strtok(NULL, "#");
        creditHours=atoi(my_student_information);

        my_student_information= strtok(NULL, "#");
        strcpy(semester,my_student_information);

        Course* course = CreateCourse(courseCode, courseTitle, creditHours, semester);
        tree = Insert(name, id, major, course, tree);

    }
    fclose(student);
    return tree;
}

AVLnodePtr insert_from_user(AVLnodePtr tree)  //function to insert student by the user
{
    char name[50], major[50];
    int id, numCourses;

    printf("Enter student ID: ");
    scanf("%d", &id);
    getchar();

    printf("Enter student name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter major: ");
    fgets(major, sizeof(major), stdin);
    major[strcspn(major, "\n")] = 0;

    printf("Enter number of courses: ");
    scanf("%d", &numCourses);
    getchar();
    //using pointer on the linked list to save the courses
    Course* head = NULL;
    Course* tail = NULL;

    for (int i = 0; i < numCourses; i++)  // to add any number of the courses
    {

        char code[20], title[50], semester[20];
        int credit;

        printf("Course %d code: ", i + 1);
        fgets(code, sizeof(code), stdin);
        code[strcspn(code, "\n")] = 0;

        printf("Course %d title: ", i + 1);
        fgets(title, sizeof(title), stdin);
        title[strcspn(title, "\n")] = 0;

        printf("Course %d credit hours: ", i + 1);
        scanf("%d", &credit);
        getchar();

        printf("Course %d semester: ", i + 1);
        fgets(semester, sizeof(semester), stdin);
        semester[strcspn(semester, "\n")] = 0;

        Course* c = CreateCourse(code, title, credit, semester);
        if (!head)
            head = tail = c;
        else
        {
            tail->next = c;
            tail = c;
        }
    }

    tree = Insert(name, id, major, head, tree);
    printf("Student added successfully to the tree.\n");
    return tree;
}
AVLnodePtr delete_function (int id,AVLnodePtr tree) //function to delete specific student
{
    if(tree==NULL)
    {
        return NULL;
    }
    if(id <tree->studentID)  // delete from the left side tree
    {
        tree->Left=delete_function(id,tree->Left);
    }
    else if(id>tree->studentID)  // delete from the right side tree
    {
        tree->Right=delete_function(id,tree->Right);
    }
    else
    {
        if(tree->Left&&tree->Right)  // the node needed to delete it is leaf
        {

            AVLnodePtr temp=FindMax(tree->Left);//new rote is the maximum node in the left side of the tree
            tree->studentID=temp->studentID;
            strcpy(tree->studentName,temp->studentName);
            tree->courses=temp->courses;
            strcpy(tree->major,temp->major);
            tree->Left = delete_function(temp->studentID, tree->Left);
        }
        else  // the node has at least 1 child
        {

            AVLnodePtr temp = tree;
            if (tree->Left == NULL)
                tree = tree->Right;
            else
                tree = tree->Left;

            free(temp);
        }
    }
    if (tree == NULL)
        return NULL;
    tree->Height = 1 + Max(Height(tree->Left), Height(tree->Right));


    if (Height (tree->Left) - Height (tree->Right) == 2)  // left longer than right
    {

        if (Height (tree->Left->Left) >= Height (tree->Left->Right))
            return SingleRotateWithLeft(tree);
        else
            return DoubleRotateWithLeft(tree);
    }

    if (Height (tree->Right) - Height (tree->Left) == 2)  //right longer than left
    {

        if (Height (tree->Right->Right) >= Height (tree->Right->Left))
            return SingleRotateWithRight(tree);
        else
            return DoubleRotateWithRight(tree);
    }

    return tree;

}

AVLnodePtr delete_student(AVLnodePtr tree)  // function to delete student by specific id
{

    int id_delete;
    if (tree == NULL)
    {
        printf("the tree is empty so there aren't any thing to delete it ....\n");
        return NULL;
    }

    printf("Enter the student id to delete his/her information:\n");
    scanf("%d", &id_delete);

    tree = delete_function(id_delete, tree);
    printf("Student deleted successfully .\n");
    return tree;
}

int student_take_this_course(Course *course, char course_name[]) //function to checking if the student take the course
{
    while(course!=NULL)
    {
        if(strcmp(course->course_Title,course_name)==0)
        {
            return 1;
        }
        course=course->next;
    }
    return 0;
}
void printStudentsInCourse(AVLnodePtr tree, char courseName[], int* found) //printing the student name in the same course
{
    if (tree == NULL)
        return;
    printStudentsInCourse(tree->Left, courseName, &found);//searching in the left

    if (student_take_this_course(tree->courses, courseName)) // searching in the current node
    {
        printf("Student Name: %s\n", tree->studentName);
        *found = 1;
    }

    printStudentsInCourse(tree->Right, courseName,& found);// searching in the right
}

void findStudentsByCourse(AVLnodePtr tree) // finding all students in the same course by course title entered by user
{
    char courseName[100];
    int found = 0;
    printf("Enter course name: ");
    fgets(courseName, sizeof(courseName), stdin);
    courseName[strcspn(courseName, "\n")] = 0;

    printStudentsInCourse(tree, courseName, &found);
}

AVLnodePtr search_by_name(AVLnodePtr tree, char* name)   // to searching during to name
{

    if (tree == NULL)
        return NULL;

    AVLnodePtr found = search_by_name(tree->Left, name);//searching on left
    if (found != NULL)
        return found;

    if (strcmp(tree->studentName, name) == 0)//checking the current node
        return tree;

    return search_by_name(tree->Right, name);// searching on the right
}

AVLnodePtr find_student_and_Update(AVLnodePtr tree) //function to find specific student by using name
{
    if (tree == NULL)
    {
        printf("Tree is empty.\n");
        return tree;
    }

    char name[100];
    printf("Enter the name of student to find him/her: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    AVLnodePtr node = search_by_name(tree, name);
    if (node == NULL)
    {
        printf("Student not found.\n");
        return tree;
    }

    printf("\nStudent found:\n");
    printf("Name: %s\n", node->studentName);
    printf("ID: %d\n", node->studentID);
    printf("Major: %s\n", node->major);

    Course *course = node->courses;
    while (course != NULL)
    {
        printf("Course code: %s, title: %s, credit: %d, semester: %s\n",
               course->course_Code, course->course_Title,
               course->credit_Hours, course->semester);
        course = course->next;
    }

    printf("\nDo you want to update any information? (1: Yes, 0: No): ");
    int update_choice;
    scanf("%d", &update_choice);
    getchar();

    if (update_choice == 0)
    {
        printf("No updates made.\n");
        return tree;
    }

    int field_choice;
    do
    {
        printf("\nWhat do you want to update?\n");
        printf("1. Name\n");
        printf("2. ID\n");
        printf("3. Major\n");
        printf("4. Courses\n");
        printf("5. Finish updating\n");
        printf("6.Exit \n");
        printf("Enter choice: ");
        scanf("%d", &field_choice);
        getchar();

        switch (field_choice)
        {
        case 1:
        {
            char new_name[100];
            printf("Enter new name: ");
            fgets(new_name, sizeof(new_name), stdin);
            new_name[strcspn(new_name, "\n")] = 0;
            strcpy(node->studentName, new_name);
            break;
        }

        case 2:
        {
            int new_id;
            printf("Enter new ID: ");
            scanf("%d", &new_id);
            getchar();

            Course *courses_backup = node->courses;
            char name_backup[100], major_backup[100];
            strcpy(name_backup, node->studentName);
            strcpy(major_backup, node->major);

            tree = delete_function(node->studentID, tree);
            tree = Insert(name_backup, new_id, major_backup, courses_backup, tree);

            printf("ID updated successfully.\n");
            return tree;
        }

        case 3:
        {
            char new_major[100];
            printf("Enter new major: ");
            fgets(new_major, sizeof(new_major), stdin);
            new_major[strcspn(new_major, "\n")] = 0;
            strcpy(node->major, new_major);
            break;
        }

        case 4:
        {
            int numCourses;
            printf("Enter number of courses: ");
            scanf("%d", &numCourses);
            getchar();

            Course *c = node->courses;
            while (c != NULL)
            {
                Course *temp = c;
                c = c->next;
                free(temp);
            }
            node->courses = NULL;

            Course *head = NULL, *tail = NULL;
            for (int i = 0; i < numCourses; i++)
            {
                char code[50], title[50], semester[50];
                int credit;

                printf("Course %d code: ", i + 1);
                fgets(code, sizeof(code), stdin);
                code[strcspn(code, "\n")] = 0;

                printf("Course %d title: ", i + 1);
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;

                printf("Course %d credit hours: ");
                scanf("%d", &credit);
                getchar();

                printf("Course %d semester: ");
                fgets(semester, sizeof(semester), stdin);
                semester[strcspn(semester, "\n")] = 0;

                Course *newCourse = CreateCourse(code, title, credit, semester);
                if (!head)
                    head = tail = newCourse;
                else
                {
                    tail->next = newCourse;
                    tail = newCourse;
                }
            }
            node->courses = head;
            break;
        }

        case 5:
            printf("Finished updating.\n");
            break;
        case 6:
              printf("Exiting the hash \n");
            exit(0);
            break;default:
            printf("Invalid choice.\n");
        }

    }
    while (field_choice != 0);

    return tree;
}// the end of AVL tree code
//starting hash code
#define TABLE_SIZE 101
HashEntry hashTable[TABLE_SIZE];
void initHashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        hashTable[i].status = EMPTY;
        hashTable[i].id = 0;
        hashTable[i].courses = NULL;
        strcpy(hashTable[i].name, "");
        strcpy(hashTable[i].major, "");
    }
}
void fillHashFromAVL(AVLnodePtr tree)
{
    if (tree == NULL) return;

    fillHashFromAVL(tree->Left);

    Course* coursesCopy = NULL;
    Course* tail = NULL;
    Course* c = tree->courses;

    while (c != NULL)
    {
        Course* newCourse = CreateCourse(c->course_Code, c->course_Title, c->credit_Hours, c->semester);
        if (!coursesCopy) coursesCopy = tail = newCourse;
        else
        {
            tail->next = newCourse;
            tail = newCourse;
        }
        c = c->next;
    }

    insertHashEntry(tree->studentName, tree->studentID, tree->major, coursesCopy);

    fillHashFromAVL(tree->Right);
}

void printHashTableSize()
{
    int count = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (hashTable[i].status == OCCUPIED)
            count++;
    }
    printf("Hash table size: %d\n", TABLE_SIZE);
    printf("Number of occupied entries: %d\n", count);
}
int hashFunction(int id)
{
    return id % TABLE_SIZE;
}
void insertHashEntry(char* name, int id, char* major, Course* courses)
{
    int index = hashFunction(id);
    int startIndex = index;

    while (hashTable[index].status == OCCUPIED)
    {
        index = (index + 1) % TABLE_SIZE;
        if (index == startIndex)
        {
            printf("Hash table is full!\n");
            return;
        }
    }

    strcpy(hashTable[index].name, name);
    hashTable[index].id = id;
    strcpy(hashTable[index].major, major);
    hashTable[index].courses = courses;
    hashTable[index].status = OCCUPIED;
}
void printHashTable()
{
    printf("Index\tStatus\t\tID\tName\t\tMajor\n");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        printf("%d\t", i);
        if (hashTable[i].status == EMPTY)
            printf("EMPTY\t\t-\t-\t-\n");
        else if (hashTable[i].status == DELETED)
            printf("DELETED\t\t-\t-\t-\n");
        else if (hashTable[i].status == OCCUPIED)
            printf("OCCUPIED\t%d\t%s\t%s\n",
                   hashTable[i].id,
                   hashTable[i].name,
                   hashTable[i].major);
    }
}
void printUsedHashFunction1()
{
    printf("The used hash function is: id %d TABLE_SIZE\n",TABLE_SIZE);
    printf("It calculates the index by taking the student ID modulo the table size.\n");
}

void printUsedHashFunction2()
{
    printf("The used hash function is: DJB2 string hash\n");
    printf("It calculates the index by iterating over each character of the name and updating the hash.\n");
}
void insertStudentHash()
{
    char name[100], major[100];
    int id, numCourses;

    printf("Enter student ID: ");
    scanf("%d", &id);
    getchar();

    printf("Enter student name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter student major: ");
    fgets(major, sizeof(major), stdin);
    major[strcspn(major, "\n")] = 0;

    printf("Enter number of courses: ");
    scanf("%d", &numCourses);
    getchar();

    Course* head = NULL;
    Course* tail = NULL;

    for (int i = 0; i < numCourses; i++)
    {
        char code[20], title[50], semester[20];
        int credit;

        printf("Course %d code: ", i + 1);
        fgets(code, sizeof(code), stdin);
        code[strcspn(code, "\n")] = 0;

        printf("Course %d title: ", i + 1);
        fgets(title, sizeof(title), stdin);
        title[strcspn(title, "\n")] = 0;

        printf("Course %d credit hours: ", i + 1);
        scanf("%d", &credit);
        getchar();

        printf("Course %d semester: ", i + 1);
        fgets(semester, sizeof(semester), stdin);
        semester[strcspn(semester, "\n")] = 0;

        Course* c = CreateCourse(code, title, credit, semester);
        if (!head) head = tail = c;
        else
        {
            tail->next = c;
            tail = c;
        }
    }

    insertHashEntry(name, id, major, head);
    printf("Student added successfully to the hash table.\n");
}
int searchStudentHash(char* name)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (hashTable[i].status == OCCUPIED && strcmp(hashTable[i].name, name) == 0)
        {
            printf("Student found at index %d:\n", i);
            printf("ID: %d\n", hashTable[i].id);
            printf("Name: %s\n", hashTable[i].name);
            printf("Major: %s\n", hashTable[i].major);
            Course* c = hashTable[i].courses;
            while (c != NULL)
            {
                printf("  Course Code: %s\n", c->course_Code);
                printf("  Course Title: %s\n", c->course_Title);
                printf("  Credit Hours: %d\n", c->credit_Hours);
                printf("  Semester: %s\n", c->semester);
                c = c->next;
            }
            return i;
        }
    }
    printf("Student not found!\n");
    return -1;
}
void deleteStudentHash(char* name)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (hashTable[i].status == OCCUPIED && strcmp(hashTable[i].name, name) == 0)
        {
            hashTable[i].status = DELETED;
            freeCourseList(hashTable[i].courses);
            hashTable[i].courses = NULL;
            strcpy(hashTable[i].name, "");
            strcpy(hashTable[i].major, "");
            hashTable[i].id = 0;
            printf("Student deleted successfully at index %d.\n", i);
            return;
        }
    }
    printf("Student not found!\n");
}
void saveHashTableToFile()
{
    FILE *file = fopen("reg.txt", "w");
    if (!file)
    {
        printf("Unable to open file for writing!\n");
        return;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (hashTable[i].status == OCCUPIED)
        {
            Course *c = hashTable[i].courses;
            while (c != NULL)
            {
                fprintf(file, "%s#%d#%s#%s#%s#%d#%s\n",
                        hashTable[i].name,
                        hashTable[i].id,
                        hashTable[i].major,
                        c->course_Code,
                        c->course_Title,
                        c->credit_Hours,
                        c->semester);
                c = c->next;
            }
        }
    }

    fclose(file);
    printf("Hash table saved successfully to reg.txt.\n");
}
//the end of hashing code

void printMenu()
{
    printf("\n=========== Student Registration System ===========\n");
    printf("1. Load data from file (reg.txt)\n");
    printf("2. Insert new student registration\n");
    printf("3. Find student by name and update information\n");
    printf("4. List all students registered in a specific course\n");
    printf("5. Delete a student registration\n");
    printf("6. Save students data to file (students_hash.data)\n");
    printf("7. Print all students (In-Order Traversal)\n");
    printf("8. Exit\n");
    printf("===================================================\n");
    printf("Enter your choice: ");
}

int main()
{
    int choice;
    AVLnodePtr tree = NULL;
    tree = MakeEmpty(tree);

    do
    {
        printMenu();
        scanf("%d", &choice);
        getchar();

        switch(choice)
        {
        case 1:
            tree = read_file(tree);
            printf("Data loaded successfully.\n");
            break;
        case 2:
            tree = insert_from_user(tree);
            break;
        case 3:
            tree = find_student_and_Update(tree);
            break;
        case 4:
            findStudentsByCourse(tree);
            break;

        case 5:
            tree= delete_student(tree);
            break;
        case 6:

            initHashTable();

            int choice;
            do
            {
                printf("\n========== Hash Table Menu ==========\n");
                printf("1. Print hash table\n");
                printf("2. Print hash table size\n");
                printf("3. Insert new student\n");
                printf("4. Search for	a specific	student.\n");
                printf("5. Delete a specific record\n");
                printf("6. Save	hash table back to the file “reg.txt”\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);
                getchar();

                switch (choice)
                {
                case 1:

                    fillHashFromAVL(tree);
                    printHashTable();
                    break;
                case 2:
                    printHashTableSize();
                    break;
                case 3:
                    insertStudentHash();
                    break;
                case 4:
                {
                    char name[100];
                    printf("Enter student name to search: ");
                    fgets(name, sizeof(name), stdin);
                    name[strcspn(name, "\n")] = 0;
                    searchStudentHash(name);
                    break;
                }
                case 5:
                {
                    char name[100];
                    printf("Enter student name to delete: ");
                    fgets(name, sizeof(name), stdin);
                    name[strcspn(name, "\n")] = 0;
                    deleteStudentHash(name);
                    break;
                }
                case 6:
                    saveHashTableToFile();
                    break;
                case 7:
                    printf("Going out the hash ..\n");

                default:
                    printf("Invalid choice! Try again.\n");
                }
            }
            while (choice != 7);

            break;

        case 7:
            printf("Printing Data In-Order:\n");
            PrintInOrder(tree);
            break;

        case 8:

            printf("Exiting the program.\n");
            exit(0);
            break;
        default:
            printf("Invalid choice! Try again.\n");
            break;
        }

    }
    while(choice != 0);

    return 0;
}
