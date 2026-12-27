#include <stdio.h>
#include <stdbool.h>

//Kişilerin bilgilerini bulunduran yapı

struct Person
{
    char name[100];
    int no;
};

int main()
{
    bool kontrol[60] = {false};

    //Toplantıya katılan kişilerin bilgilerinin tutulduğu dosya okuma modunda açılır

    FILE *f = fopen("bayram1.txt", "r");


    struct Person person;

    //bayram1.txt dosyasının açılıp açılmadığı kontrol edilir

    if (f)
    {

        //Dosyadan okunan veriler person nesnesinin üyelerine atanır.

        while (fscanf(f, "%d %99[^\n]", &person.no, person.name) == 2)
        {
            if (person.no>=1 && person.no<=60)
            {

                //Dizi indisleri 0'dan başladığı için daire numarasından 1 çıkarılır.
                //İlgili dairenin toplantıya katıldığı işaretlenir.

                kontrol[(person.no) - 1] = 1;
            }
        }
    }

    else
    {

        //Dosya açılamazsa hata mesajı yazdırılır ve program sonlandırılır 

        printf("Dosya açılamadı");
        return 1;
    }

    fclose(f);

    //Toplantıya hiçbir üyesi katılmayan dairelerin numaralarının yazılacağı dosya yazma modunda açılır

    FILE *f2 = fopen("gelmeyenler.txt", "w");

    //gelmeyenler.txt dosyasının açılıp açılmadığı kontrol edilir

    if (f2)
    {
        fprintf(f2,"Gelmeyenler : \n");
        for (int i = 0; i < 60; i++)
        {

            //kontrol dizisi kullanılarak hiçbir üyesi toplantıya katılmayan dairelerin numarası bulunur ve gelmeyenler.txt dosyasına yazılır

            if (kontrol[i] == 0)
            {
                fprintf(f2, "%d\n", (i + 1));
            }
        }
    }

    else
    {

        //Dosya açılamazsa hata mesajı yazdırılır ve program sonlandırılır

        printf("Dosya açılamadı");
        return 1;
    }

    fclose(f2);
    return 0;
}