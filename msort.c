#include "sort.h"

/*
  Нийлүүлэн эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
 */
#define CUTOFF 10

/*
  a, b хаяганд хадгалагдсан сурагчдыг нэрээр жиших функц.
  a->name, b->name-ээс их бол -1, тэнцүү бол 0, бага бол 1-ийг буцаана.
  
*/
int nereer(const Student *a, const Student *b)
{
        if(strcmp(a->name, b->name) > 0)
            return -1;
        if(strcmp(a->name, b->name) == 0)
            return 0;
        return 1;
}

/*
  a, b хаяганд хадгалагдсан сурагчдыг насаар нь жиших функц.
  a->age, b->age-ээс их бол -1, тэнцүү бол 0, бага бол 1-ийг буцаана.
*/
int nasaar(const Student *a, const Student *b)
{
        if(a->age > b->age)
            return -1;
        if(a->age < b->age)
            return 1;
        return 0;
}

/*
  a, b хаяганд хадгалагдсан сурагчдыг голчоор  нь жиших функц.
  a->gpa, b->gpa-ээс их бол -1, тэнцүү бол 0, бага бол 1-ийг буцаана.  
*/
int golchoor(const Student *a, const Student *b)
{
         if(a->gpa > b->gpa)
            return -1;
        if(a->gpa < b->gpa)
            return 1;
        return 0;
	
}


/*
  Оруулан эрэмбэлэх функц.
  Жиших үйлдлийг less функцэн заагчийг ашиглан хийнэ.
  Уг функц нь эрэмбэлэхдээ a хүснэгтийн lo-оос
  hi завсыг л зөвхөн эрэмбэлнэ.
*/
void insertion_sort(Student a[],
                    int lo, int hi,
                    int (*less)(const Student *, const Student *))
{
        	int i, j;
            Student t;
            for(i = lo + 1; i <= hi;i++){
                for(j = i;j > lo;j--){
                    if(less(&a[j], &a[j-1]) < 0){
                         t = a[j - 1];
                        a[j- 1] = a[j];
                        a[j] = t;
                    }
                    else
                        break;
                }
            }
}
/*
  Нийлүүлсэн эрэмбэлэх аргын mege үйлдэл.
  Уг функц нь a хүснэгтэд [lo; mid], [mid+1; hi] завсарт
  эрэмбэлэгдсэн хүснэгтийг нийлүүлэн [lo; hi] завсарт эрэмбэлэгдсэн хүснэгт болгоно.
  aux хүснэгт нь нэмэлтээр ашиглах хүснэгт. Оюутнуудыг хооронд нь жишихдээ less функцэн
  заагчийг ашиглана.
*/
void merge(Student a[],
           Student aux[],
           int lo,
           int mid,
           int hi,
           int (*less)(const Student *, const Student *))
{
        int i, j, k;
        for(i = lo;i <= hi;i++){
            aux[i] = a[i];
        }
        for(k = lo;k <=hi; k++){
            for(j = mid + 1;j <= hi;j++){
                if(i > mid)
                    aux[k] = a[j++];
                else if(j > hi)
                    aux[k] = a[i++];
                else if(less(&a[i], &a[j]) < 0){
                    a[k] = aux[j];
                    k++;
                }
                else{
                    a[k] = aux[i];
                    k++;
                }
            }
        }

}


/*
  Нийлүүлсэн эрэмбэлэх функц.
  hi - lo <= CUTOFF бол оруулан эрэмбэлэх аргыг хэрэглэнэ.
  Жиших үйлдлийг less функцэн заагчийг ашиглан хийнэ.
  Уг функц нь merge, insertion_sort функцүүдийг дуудан ашиглах ёстой.
*/
void mergesort(Student a[],
               Student aux[],
               int lo,
               int hi,
               int (*less)(const Student *, const Student *))
{
        if(hi - lo <= CUTOFF){
            insertion_sort(a, lo, hi, less);
            return;
        }
        int i, mid;
        mid = (lo + hi) / 2;
        mergesort(a, aux, lo, mid, less);
        mergesort(a, aux, mid + 1, hi, less);
        merge(a,aux , lo, mid, hi, less);

}
