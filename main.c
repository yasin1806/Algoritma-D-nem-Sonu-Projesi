#include <stdio.h>    /* FILE, fopen, fclose, fscanf, fprintf, printf */
#include <stdlib.h>   /* realloc, free */

typedef char Kimlik[20];  /* "Kimlik" = 20 karakterlik yazi */

int main()
{
    Kimlik *liste = NULL;      /* buyuyebilen kimlik listesi (baslangicta bos) */
    Kimlik *gecici = NULL;     /* realloc hata verirse eski adresi kaybetmemek icin */
    Kimlik kimlik;             /* dosyadan o an okunan numara */
    int n = 0;                 /* listedeki kayit sayisi */
    int i, j, sayac, ayni;
    FILE *giris;
    FILE *casus;

    giris = fopen("giris.txt", "r");
    if (giris == NULL)
    {
        printf("giris.txt acilamadi!\n");
        return 1;
    }

    casus = fopen("casus.txt", "w");
    if (casus == NULL)
    {
        printf("casus.txt acilamadi!\n");
        fclose(giris);
        return 1;
    }

    while (fscanf(giris, "%19s", kimlik) == 1) {
        sayac = 0;

        /* listedeki her numarayla karsilastir */
        for (i = 0; i < n; i++)
        {
            ayni = 1;   /* once ayni kabul et */

            /* harf harf bak */
            for (j = 0; liste[i][j] != '\0' || kimlik[j] != '\0'; j++)
            {
                if (liste[i][j] != kimlik[j])
                {
                    ayni = 0;   /* farkli cikti */
                    break;
                }
            }

            if (ayni == 1)
            {
                sayac++;
            }
        }

        /* daha once 1 kez gorulduyse casus.txt dosyasina yaz */
        if (sayac == 1)
        {
            fprintf(casus, "%s\n", kimlik);
        }

        /* listeyi guvenli sekilde 1 satir buyut */
        gecici = realloc(liste, (n+1) * sizeof(Kimlik));
        if (gecici == NULL)
        {
            printf("Bellek yetersiz!\n");
            free(liste);
            fclose(giris);
            fclose(casus);
            return 1;
        }
        liste = gecici;

        /* numarayi harf harf listeye kopyala */
        for (j = 0; kimlik[j] != '\0'; j++)
        {
            liste[n][j] = kimlik[j];
        }
        liste[n][j] = '\0';   /* yazinin sonunu belirt */

        n++;
    }
        if (n == 0)
        {
            printf("Veri bulunamadi!\n");
            fclose(giris);
            fclose(casus);
            return 0;
        }
    free(liste);
    fclose(giris);
    fclose(casus);
    printf("Islem tamam. Sonuclar casus.txt dosyasinda.\n");

    return 0;
}