#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct Series{
    int seriesId;
    char seriesName[30];
    char seriesCategory[30];
    char seriesAge[4];
    struct Series *prev;
    struct Series *next;
    struct Episodes *head_episode_series; 
    struct Episodes *tail_episode_series;
}Series;

Series *head_series=NULL;
Series *tail_series=NULL;
Series *temp_series=NULL;
Series *temp2_series=NULL;

typedef struct Episodes{
    int eseriesId;
    int seasonId;
    int episodeId;
    char episodeName[50];
    char episodeDirector[30];
    struct Episodes *prev;
    struct Episodes *next;
}Episodes;

Episodes *head_episodes=NULL;
Episodes *tail_episodes=NULL;
Episodes *temp_episodes=NULL;
Episodes *temp2_episodes=NULL;

/////////
char arananYas[5],arananDirector[30],arananKategori[20],arananBolum[40],arananDizi[40],SilinecekDizi[40],yeniBolumAdi[50],yeniDirector[30];
int arananSezon,aranandiziID,arananBolumID,sayac=0,counter=0;
////////

void file_sorting(){
    if(head_series==NULL){
        printf("FILE IS EMPTY!!!\n");
        return;
    }
    FILE *temp = fopen("series.txt", "w");
    if(temp == NULL){
        printf("FILE DON'T OPEN!\n");
        return;
    }
    Series *gecici=head_series;
    while(gecici!=NULL){
        fprintf(temp,"%d,%s,%s,%s\n",gecici->seriesId,gecici->seriesName,gecici->seriesCategory,gecici->seriesAge);
        gecici = gecici->next;
    }
    fclose(temp);
}

void series_txt_add(FILE *dosya_dizi, Series gecici){
    rewind(dosya_dizi);
    if(fgetc(dosya_dizi)==EOF){//bu boşsa 
        printf("\tNo Saved Data\n");
        head_series=NULL;
        tail_series=NULL;
        return;
    }
    rewind(dosya_dizi);
    while(fscanf(dosya_dizi,"%d,%[^,],%[^,],%[^\n]",&gecici.seriesId,gecici.seriesName,gecici.seriesCategory,gecici.seriesAge)==4){
        Series *newNode=(struct Series*)malloc(sizeof(struct Series));
        strcpy(newNode->seriesName,gecici.seriesName);
        strcpy(newNode->seriesCategory,gecici.seriesCategory);
        strcpy(newNode->seriesAge,gecici.seriesAge);
        newNode->seriesId=gecici.seriesId;
        newNode->head_episode_series = NULL;
        newNode->tail_episode_series = NULL;
        if(head_series==NULL){
            printf("\tSeries Record List Created.\nFirst Series Added Successfully.\n");
            newNode->prev=NULL;
            newNode->next=NULL;
            head_series=tail_series=newNode;
        }
        else if(head_series->seriesId>newNode->seriesId){
            printf("\tSerie saved succesfully.\n");
            newNode->prev=NULL;
            newNode->next=head_series;
            head_series->prev=newNode;
            head_series=newNode;
        }
        else{
            //yani büyükse atıyorum 2 küçüktür 4 yani head sabit kalıcak 
            temp_series=head_series;
            //temp heade eşit oldu
            //kendinden küçük görene kadar döncek
            while(temp_series->next!=NULL && temp_series->next->seriesId < newNode->seriesId){
                temp_series=temp_series->next;//ilerle
            }
            //kendinden büyük görünce
            newNode->next = temp_series->next;
            newNode->prev = temp_series;

            if (temp_series->next != NULL) {
                temp_series->next->prev = newNode;
            } 
            else {
            // Eğer sona ekleniyorsa tail güncelle
            tail_series = newNode;
            }
            temp_series->next = newNode;
        }
        printf("\tAll arrays in the file have been uploaded to memory.\n");
    }
}

void series_add(FILE *dosya_dizi,Series gecici){
    //Belleğe yazma
    Series *newNode=(struct Series*)malloc(sizeof(struct Series));
    strcpy(newNode->seriesName,gecici.seriesName);
    strcpy(newNode->seriesCategory,gecici.seriesCategory);
    strcpy(newNode->seriesAge,gecici.seriesAge);
    newNode->seriesId=gecici.seriesId;
    newNode->head_episode_series = NULL;
    newNode->tail_episode_series = NULL;
    if(head_series==NULL){
        printf("\tSeries Record List Created.\nFirst Series Added Successfully.\n");
        newNode->prev=NULL;
        newNode->next=NULL;
        head_series=tail_series=newNode;
    }
    else if(gecici.seriesId < head_series->seriesId){ // başa ekle
        newNode->next = head_series;
        head_series->prev = newNode;
        head_series = newNode;
        printf("\tSeries successfully added to the head of the list.\n");
    }
    else{ // araya veya sona ekle
        temp_series = head_series;
        while(temp_series->next != NULL && temp_series->next->seriesId < newNode->seriesId){
            temp_series = temp_series->next;
        }

        newNode->next = temp_series->next;
        newNode->prev = temp_series;

        if(temp_series->next != NULL){
            temp_series->next->prev = newNode;
        } else {
            tail_series = newNode; // sona eklediyse tail güncel
        }
        temp_series->next = newNode;
    }
}

void episodes__add(FILE *dosya_bolum, Episodes gecici){
    int bulundu=0;
    temp_series=head_series;
    while(temp_series!=NULL){
        if(temp_series->seriesId==gecici.eseriesId){
            bulundu=1;
            temp2_series=temp_series;
            break;
        }
        temp_series=temp_series->next;
    }
    if(bulundu==0){
        printf("\tThe serie with the id you entered was not found");
        return;
    }
    Episodes *newNode=(struct Episodes*)malloc(sizeof(struct Episodes));
    
    newNode->episodeId=gecici.episodeId;
    newNode->seasonId=gecici.seasonId;
    newNode->eseriesId=gecici.eseriesId;
    strcpy(newNode->episodeName,gecici.episodeName);
    strcpy(newNode->episodeDirector,gecici.episodeDirector);
    newNode->prev=NULL;
    newNode->next=NULL;
    
    if(temp2_series->head_episode_series==NULL){
        temp2_series->tail_episode_series=temp2_series->head_episode_series=newNode;
    }
    else{
        temp2_series->tail_episode_series->next=newNode;
        newNode->prev=temp2_series->tail_episode_series;
        temp2_series->tail_episode_series=newNode;
    }
    
    fprintf(dosya_bolum,"%d,%d,%d,%s,%s\n",gecici.eseriesId,gecici.seasonId,gecici.episodeId,gecici.episodeName,gecici.episodeDirector);
    fflush(dosya_bolum);
}

int series_id(FILE *dosya_dizi , int id){
    Series gecici;
    rewind(dosya_dizi);
    while(fscanf(dosya_dizi,"%d,%[^,],%[^,],%[^\n]",&gecici.seriesId,gecici.seriesName,gecici.seriesCategory,gecici.seriesAge)==4){
        if(id==gecici.seriesId){
            return 1;
        }
    }
    return 0;
}

void episode_file_first(FILE *dosya_bolum,Episodes gecici){
    rewind(dosya_bolum);
    while(fscanf(dosya_bolum,"%d,%d,%d,%[^,],%[^\n]",&gecici.eseriesId,&gecici.seasonId,&gecici.episodeId,gecici.episodeName,gecici.episodeDirector)==5){
        temp_series=head_series;
        Episodes *newNode=(struct Episodes*)malloc(sizeof(struct Episodes));
        newNode->prev=NULL;
        newNode->next=NULL;
        newNode->episodeId=gecici.episodeId;
        newNode->seasonId=gecici.seasonId;
        newNode->eseriesId=gecici.eseriesId;
        strcpy(newNode->episodeName,gecici.episodeName);
        strcpy(newNode->episodeDirector,gecici.episodeDirector);
        while(temp_series!=NULL){
            //dosyayı tek tek tarıyoruz
            if(temp_series->seriesId==gecici.eseriesId){
                if(temp_series->head_episode_series==NULL){
                temp_series->head_episode_series=temp_series->tail_episode_series=newNode;
                 }
                else{
                temp_series->tail_episode_series->next=newNode;
                newNode->prev=temp_series->tail_episode_series;
                temp_series->tail_episode_series=newNode;
                }
                // break;
            }
            temp_series=temp_series->next;
        }
    }
}

void series_scan_age(FILE *dosya_seri){
    Series gecici;
    int bulundu=0;
    temp_series=head_series;
    if(head_series==NULL){
        printf("\tNo found saved serie");
        return;
    }
    else{//head kısmı doluysa
        while(temp_series!=NULL){
            if(strcmp(temp_series->seriesAge,arananYas)==0){
                printf("\tSERIE ID:%d\n",temp_series->seriesId);
                printf("\tSERIE NAME:%s\n",temp_series->seriesName);
                printf("\tSERIE CATEGORY:%s\n",temp_series->seriesCategory);
                printf("\tSERIE AGE GROUP:%s\n",temp_series->seriesAge);
                bulundu=1;           
            }
            temp_series=temp_series->next;
        }
    }
           
    if(bulundu==0){
        printf("\tThe series you were looking for was not found.");
        return;
    }
}

void series_scan_category(FILE *dosya_seri){
    Series gecici;
    int bulundu=0;
    temp_series=head_series;
    if(head_series==NULL){
        printf("\tRegistered serie not found.");
        return;
    }
    else{//head kısmı doluysa
        while(temp_series!=NULL){
            if(strcmp(temp_series->seriesCategory,arananKategori)==0){
                printf("\tSERIE ID:%d\n",temp_series->seriesId);
                printf("\tSERIE NAME:%s\n",temp_series->seriesName);
                printf("\tSERIE CATEGORY:%s\n",temp_series->seriesCategory);
                printf("\tSERIE AGE GROUP:%s\n",temp_series->seriesAge);
                bulundu=1;           
            }
            temp_series=temp_series->next;
        }
    }
           
    if(bulundu==0){
        printf("\tThe series you were looking for was not found.");
        return;
    }
}

void episodes_scan_director(FILE *dosya_bolum,Episodes gecici){
    int bulundu=0;
    temp_series=head_series;
    if(head_series==NULL){
        printf("\tRegistered serie not found.");
        return;
    }
    while(temp_series!=NULL){
        temp_episodes = temp_series->head_episode_series;
        while(temp_episodes!=NULL){
            if(strcmp(temp_episodes->episodeDirector,arananDirector)==0){
                printf("\t--------------------------\n");
                printf("\tSERIES ID:%d\n",temp_episodes->eseriesId);
                printf("\tSEASON ID:%d\n",temp_episodes->seasonId);
                printf("\tEPISODE ID:%d\n",temp_episodes->episodeId);
                printf("\tEPISODE NAME:%s\n",temp_episodes->episodeName);
                printf("\tDIRECTOR NAME:%s\n",temp_episodes->episodeDirector);
                printf("\t--------------------------\n");

                bulundu=1;
            }
            temp_episodes=temp_episodes->next;
        }
        temp_series=temp_series->next;
    }
    if(bulundu==0){
        printf("\tNOT FOUND DIRECTOR");
        return;
    }
}

int series_name_to_id(FILE *dosya_dizi){
    Series gecici;
    rewind(dosya_dizi);
    while(fscanf(dosya_dizi,"%d,%[^,],%[^,],%[^\n]",&gecici.seriesId,gecici.seriesName,gecici.seriesCategory,gecici.seriesAge)==4){
        if(strcmp(arananDizi,gecici.seriesName)==0){
           return gecici.seriesId;
        }
    }
    return 0;
}

void episodes_edit(FILE *dosya_bolum, FILE *dosya_dizi){
    if(dosya_bolum == NULL){
         printf("\tepisodes.txt DON'T OPEN!!!\n");
        return; 
    }
    int founded=0;
    FILE *gecici1=fopen("temp.txt","w");
    Episodes gecici;
    int number=series_name_to_id(dosya_dizi);
    
    if(number==0){
        printf("\tSERIES NAME NOT FOUND!!!");
        return;
    }
    rewind(dosya_bolum);
    temp_series=head_series;
    while(fscanf(dosya_bolum,"%d,%d,%d,%[^,],%[^\n]",&gecici.eseriesId,&gecici.seasonId,&gecici.episodeId,gecici.episodeName,gecici.episodeDirector)==5){
        if(number==gecici.eseriesId && arananSezon==gecici.seasonId && arananBolumID==gecici.episodeId){
            printf("\tNEW EPISODE NAME: ");
            scanf(" %[^\n]",yeniBolumAdi);
            printf("\tNEW DIRECTOR NAME: ");
            scanf(" %[^\n]",yeniDirector);
            founded=1;

            strcpy(gecici.episodeName,yeniBolumAdi);
            strcpy(gecici.episodeDirector,yeniDirector);
        }
        fprintf(gecici1,"%d,%d,%d,%s,%s\n",
                gecici.eseriesId, gecici.seasonId,
                gecici.episodeId, gecici.episodeName,
                gecici.episodeDirector);
    }
    if(founded==0){
        printf("\tDON'T FOUND EPISODE!\n");
        fclose(gecici1);
        remove("temp.txt");
        return;
    }
    rewind(dosya_bolum);
    while(temp_series!=NULL){
        if(temp_series->seriesId==number){//doğru diziyi bulduk
            Episodes *temp_episodes=temp_series->head_episode_series;
            while(temp_episodes!=NULL){
                if(arananSezon==temp_episodes->seasonId && arananBolumID==temp_episodes->episodeId){
                    strcpy(temp_episodes->episodeDirector,yeniDirector);
                    strcpy(temp_episodes->episodeName,yeniBolumAdi);
                    break;
                }
                temp_episodes=temp_episodes->next;//şimdi bölümlerin içinde arıcak
            }
        }
        temp_series=temp_series->next;
    }
    fclose(dosya_bolum);  
    fclose(gecici1);
    remove("episodes.txt");
    rename("temp.txt","episodes.txt");
    printf("\tCHANGES SAVED SUCCESSFULLY.\n");
    dosya_bolum = fopen("episodes.txt","a+");
}

void series_print(FILE *dosya_dizi){
    temp_series=head_series;
    if(head_series==NULL){
        printf("\tRegistered serie not found.");
        return;
    }
    else{
        printf("\t-------SERIES--------\n");
         while(temp_series!=NULL){
            printf("\tSERIES ID:%d\n",temp_series->seriesId);
            printf("\tSERIES NAME:%s\n",temp_series->seriesName);
            printf("\tSERIES CATEGORY:%s\n",temp_series->seriesCategory);
            printf("\tSERIES AGE GROUP:%s\n",temp_series->seriesAge);
            temp_series=temp_series->next;
            printf("\t---------------------\n");
        }
    }
}

void episodes_print(FILE *dosya_bolum,FILE *dosya_dizi){
    Episodes gecici;
    rewind(dosya_bolum);
    temp_series=head_series;
    temp_episodes=temp_series->head_episode_series;
    int number=series_name_to_id(dosya_dizi);
    if(number==0){
        printf("\tNOT FOUND SERIES NAME!!!");
        return;
    }
    while(temp_series!=NULL){
        if(number==temp_series->seriesId){
            temp_episodes=temp_series->head_episode_series;
            while(temp_episodes!=NULL){
                printf("------------------------------------\n");
                printf("\tSERIES ID:%d\n",temp_episodes->eseriesId);
                printf("\tSEASON ID:%d\n",temp_episodes->seasonId);
                printf("\tEPISODE ID:%d\n",temp_episodes->episodeId);
                printf("\tEPISODE NAME:%s\n",temp_episodes->episodeName);
                printf("\tDIRECTOR NAME:%s\n",temp_episodes->episodeDirector);
                printf("------------------------------------\n");
                temp_episodes=temp_episodes->next;
            }
            return;
        }
        else{
            temp_series=temp_series->next;
        }
    }
}

void serie_delete(FILE *dosya_dizi, FILE *dosya_bolum){
    Series  gecici;
    Episodes gecici2;
    FILE *gecici1 = fopen("temp.txt","w");
    FILE *gecici3 = fopen("temp2.txt","w+");

    int number1 = 0;
    rewind(dosya_dizi);
    while (fscanf(dosya_dizi, "%d,%[^,],%[^,],%[^\n]",
                  &gecici.seriesId, gecici.seriesName, gecici.seriesCategory, gecici.seriesAge) == 4) {
        if (strcmp(SilinecekDizi, gecici.seriesName) == 0) {
            number1 = gecici.seriesId;
            break;
        }
    }

    if (number1 == 0) {
        printf("\tNo serie found to delete!\n");
        if (gecici1) fclose(gecici1);
        if (gecici3) fclose(gecici3);
        return;
    }

    Series *eleman = head_series;
    while (eleman != NULL && eleman->seriesId != number1) {
        eleman = eleman->next;
    }
    if (eleman != NULL) {
        
        if (eleman->prev!=NULL){ 
            eleman->prev->next = eleman->next;
        }
        else{
            head_series = eleman->next;
        }
        if (eleman->next!=NULL){ 
            eleman->next->prev = eleman->prev;
        }
        else{
            tail_series = eleman->prev;
        }
        if(eleman->prev==NULL && eleman->next==NULL){
            head_series=NULL;
            tail_series=NULL;
        }
        temp2_series=eleman;
    }

    rewind(dosya_dizi);
    while (fscanf(dosya_dizi, "%d,%[^,],%[^,],%[^\n]",
                  &gecici.seriesId, gecici.seriesName, gecici.seriesCategory, gecici.seriesAge) == 4) {
        if (strcmp(SilinecekDizi, gecici.seriesName) != 0) {
            fprintf(gecici1, "%d,%s,%s,%s\n",
                    gecici.seriesId, gecici.seriesName, gecici.seriesCategory, gecici.seriesAge);
        }
    }
    fclose(gecici1);
    fclose(dosya_dizi);
    remove("series.txt");
    rename("temp.txt", "series.txt");

    rewind(dosya_bolum);
    while (fscanf(dosya_bolum, "%d,%d,%d,%[^,],%[^\n]",
                  &gecici2.eseriesId, &gecici2.seasonId, &gecici2.episodeId,
                  gecici2.episodeName, gecici2.episodeDirector) == 5) {
        if (number1 != gecici2.eseriesId) {
            fprintf(gecici3, "%d,%d,%d,%s,%s\n",
                    gecici2.eseriesId, gecici2.seasonId, gecici2.episodeId,
                    gecici2.episodeName, gecici2.episodeDirector);
        }
    }
    fclose(gecici3);
    fclose(dosya_bolum);
    remove("episodes.txt");
    rename("temp2.txt", "episodes.txt");

    temp_episodes=temp2_series->head_episode_series;
    if(temp_episodes==NULL){
        return;
    }
    while(temp_episodes->next!=NULL){
            temp2_episodes=temp_episodes;
            temp_episodes=temp_episodes->next;
            temp2_episodes->next=NULL;
            temp_episodes->prev=NULL;
            free(temp2_episodes);
    }
    if(temp_episodes!=NULL){
        free(temp_episodes);
        free(temp2_series);
    }

    printf("\t'%s' AND IT'S EPISODES DELETED SUCCESSFULLY.\n", SilinecekDizi);
}

int main(){
    Series diziler;
    Episodes bolumler;
    /////
    FILE *dosya_dizi=fopen("series.txt","a+");
    FILE *dosya_bolum=fopen("episodes.txt","a+");
    series_txt_add(dosya_dizi,diziler);
    episode_file_first(dosya_bolum,bolumler);
    int select;
    while(select!=99){
        printf("\n");
        printf("------------------------------------\n");
        printf("\tWELCOME\n");
        printf("\t1->ADD\n");
        printf("\t2->DELETE\n");
        printf("\t3->EDIT\n");
        printf("\t4->SEARCH\n");
        printf("\t5->PRINT\n");
        printf("\t99->EXIT\n");
        printf("------------------------------------\n");
        printf("\tYOUR CHOOSE:");
        scanf("%d",&select);
    
        if (select==1)
        {
            int secim;
            printf("\n");
            printf("\t1->SERIES ADD\n");
            printf("\t2->EPISODE ADD\n");
            printf("\tYOUR CHOOSE:");
            scanf("%d",&secim);
            if (secim==1)
            {
                printf("\n");
                printf("\tSERIES ID:");
                scanf("%d",&diziler.seriesId);
                if(series_id(dosya_dizi,diziler.seriesId)){
                    printf("Bu ID ye sahip dizi bulunmaktadır!!");
                    continue;
                }
                printf("\tSERIES Title:");
                scanf(" %[^\n]",diziler.seriesName);
                
                printf("\tSERIES CATEGORY:");
                scanf(" %[^\n]",diziler.seriesCategory);
                
                printf("\tAGE CLASS:");
                scanf(" %[^\n]",diziler.seriesAge);
                
                series_add(NULL,diziler);
                file_sorting();
                
                ///////
                printf("Head-->\n");
                printf("\tID: %d\n", head_series->seriesId);
                printf("\tTitle: %s\n", head_series->seriesName);
                printf("\tCategory: %s\n", head_series->seriesCategory);
                printf("\tAge: %s\n", head_series->seriesAge);
                printf("Tail-->\n");
                printf("\tID: %d\n", tail_series->seriesId);
                printf("\tTitle: %s\n", tail_series->seriesName);
                printf("\tCategory: %s\n", tail_series->seriesCategory);
                printf("\tAge: %s\n", tail_series->seriesAge);
            }
            else if (secim==2)
            {
                printf("\n");
                printf("\tSERIES ID:");
                scanf("%d",&bolumler.eseriesId);
            
                printf("\tSEASON ID:");
                scanf("%d",&bolumler.seasonId);
            
                printf("\tEPISODE ID:");
                scanf("%d",&bolumler.episodeId);
                printf("\tEPISODE Title:");
                scanf(" %[^\n]",bolumler.episodeName);
                
                printf("\tDIRECTOR:");
                scanf(" %[^\n]",bolumler.episodeDirector);
                
                episodes__add(dosya_bolum,bolumler);
            }
            else{
                printf("\n");
                printf("\tWRONG SELECTION!!!");
            }
        }
        else if(select==2){
            printf("\n");
            printf("\tSERIES Title:");
            scanf(" %[^\n]",SilinecekDizi);
            serie_delete(dosya_dizi,dosya_bolum);
            dosya_dizi = fopen("series.txt", "a+");
            dosya_bolum = fopen("episodes.txt", "a+");
            
        }
        else if(select==3){
            printf("\n");
            printf("\tSERIES Title:");
            scanf(" %[^\n]",arananDizi);
            printf("\n");
            printf("\tSEASON ID:");
            scanf("%d",&arananSezon);
            printf("\n");
            printf("\tEPISODE ID:");
            scanf("%d",&arananBolumID);

            episodes_edit(dosya_bolum,dosya_dizi);
        }
        else if(select==4){
            int arama;
            printf("\n");
            printf("\t1->SEARCH for AGE\n");
            printf("\t2->SEARCH for DIRECTOR\n");
            printf("\t3->SEACRH for CATEGORY\n");
            printf("\tCHOOSE:");
            scanf("%d",&arama);
            if (arama==1){
                printf("\n");
                printf("\tAGE GROUP GİRİN:");
                scanf(" %[^\n]",arananYas);
                series_scan_age(dosya_dizi);
            }
            else if(arama==2){
                printf("\n");
                printf("\tDIRECTOR NAME:");
                scanf(" %[^\n]",arananDirector);
                episodes_scan_director(dosya_bolum,bolumler);
            }
            else if(arama==3){
                printf("\n");
                printf("\tCATEGORY NAME:");
                scanf(" %[^\n]",arananKategori);
                series_scan_category(dosya_dizi);
            }
            else{
                printf("\n");
                printf("\tERROR!!!");
            }
        }
        else if(select==5){
            int aramak;
            printf("\n");
            printf("\t1->PRINT SERIES\n");
            printf("\t2->PRINT EPISODES OF THE SERIES\n");
            printf("\tYOUR CHOOSE:");
            scanf("%d",&aramak);
            if(aramak==1){
                printf("\n");
                file_sorting(dosya_dizi);
                series_print(dosya_dizi);
            }
            else if(aramak==2){
                printf("\n");
                printf("\tSERIES NAME:");
                scanf(" %[^\n]",arananDizi);
                episodes_print(dosya_bolum,dosya_dizi);
            }
            else{
                printf("\tERROR!!!");
            }
        }
        else if(select==99){
            printf("\n");
            printf("\tBYE BYE\n");
        }
        else{
            printf("\n");
            printf("\tWRONG SELECTION!!!");
        }
    }
    
    return 0;
}