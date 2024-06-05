template <typename Type>
void selectionSort(Type* array, int size)  
{  
    int start, end; 

    start = clock();
    int i = 0;
    int j = i+ 1;
    for (i = 0; i < size; i++)
    {
        extraCounter++;
        Type temp = array[0]; 
        for (j = i+ 1; j < size; j++)
        {
          extraCounter++;
          Counter++;
            if (array[i] < array[j])
            {
                temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        if(!(j<size))extraCounter++;
    }
    if(!(i < size))extraCounter++;

    end = clock();
    size_t memmory; 
    memmory = sizeof(int)*2 + sizeof(Type);
    infoSort(end,start,memmory,Counter,extraCounter);
    clearCounters();
}  
