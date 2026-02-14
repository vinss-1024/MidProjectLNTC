#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int id;
    char merek[50];
    char tipe[30];
    int stok;
    float harga;
} rokok;

rokok mainStorage[100];
int jumlahData = 0;
rokok queue[50];
int depan = 0;
int belakang = -1;
int jumlahAntrean = 0;
rokok stack[50];
int top = -1;
char namaFile[] = "gudang_rokok.txt";
void loadFile();
void saveFile();
void menu();
int queuefull();
int queueempty();
void enqueue(rokok item);
rokok dequeue();
void viewqueue();
int stackfull();
int stackempty();
void push(rokok item);
rokok pop();
void viewstack();
void tambah(rokok item);
void viewalldata();
void viewsorteddata();
void hapusdata();
void restoredata();
void searchandedit();
void bubblesortid(rokok arr[], int n, int asc);
void bubblesortmerek(rokok arr[], int n, int asc);
int binarysearchid(rokok arr[], int n, int id);
int linearsearchmerek(rokok arr[], int n, char merek[]);
float totalnilai(int index);
int totalstok(int index);
void bersihkanBuffer();
int inputint(char teks[]);
float inputfloat(char teks[]);
void enter();

int main(){
    loadFile();
    int pilih;
    do{
        menu();
        pilih=inputint("Pilih menu: ");
        switch(pilih){
            case 1:{
                if(queuefull()){
                    printf("Antrean penuh!\n");
                    break;
                }
                rokok baru;
                baru.id=inputint("ID: ");
                printf("Merek: ");
                getchar();
                fgets(baru.merek,50,stdin);
                baru.merek[strcspn(baru.merek,"\n")]=0;
                printf("Tipe: ");
                fgets(baru.tipe,30,stdin);
                baru.tipe[strcspn(baru.tipe,"\n")]=0;
                baru.stok=inputint("Stok: ");
                baru.harga=inputfloat("Harga: ");
                enqueue(baru);
                printf("Data masuk antrean.\n");
                break;
            }
            case 2:{
                if(queueempty()){
                    printf("Antrean kosong.\n");
                }else{
                    rokok ambil=dequeue();
                    tambah(ambil);
                    printf("Data dipindah ke gudang.\n");
                }
                break;
            }
            case 3:
                viewqueue();
                break;
            case 4:
                viewalldata();
                break;
            case 5:
                hapusdata();
                break;
            case 6:
                restoredata();
                break;
            case 7:{
                printf("\n=== LAPORAN ===\n");
                printf("Jumlah Item: %d\n", jumlahData);
                if(jumlahData>0){
                    int totalS=totalstok(0);
                    float totalH=totalnilai(0);
                    printf("Total Stok: %d\n", totalS);
                    printf("Total Nilai: Rp%.2f\n", totalH);
                    if(totalS>0)
                        printf("Rata-rata Harga: Rp%.2f\n", totalH/totalS);
                }
                break;
            }
            case 0:
                saveFile();
                printf("Data disimpan. Program selesai.\n");
                break;
            default:
                printf("Pilihan salah!\n");
        }
        if(pilih!=0){
        	enter();
		}
    }
	while(pilih!=0);
    return 0;
}
void menu(){
    system("cls || clear");
    printf("\n===== SISTEM MANAJEMEN GUDANG ROKOK =====\n");
    printf("1. Tambah Data (Queue)\n");
    printf("2. Proses Antrean\n");
    printf("3. Lihat Antrean\n");
    printf("4. Lihat Semua Data\n");
    printf("5. Hapus Data\n");
    printf("6. Restore Data\n");
    printf("7. Laporan (Rekursif)\n");
    printf("0. Exit & Save\n");
    printf("=========================================\n");
}
int queuefull(){return jumlahAntrean == 50;}
int queueempty(){return jumlahAntrean == 0;}
void enqueue(rokok item){
    belakang=(belakang + 1) % 50;
    queue[belakang]=item;
    jumlahAntrean++;
}
rokok dequeue(){
    rokok item=queue[depan];
    depan=(depan + 1) % 50;
    jumlahAntrean--;
    return item;
}
void viewqueue(){
    printf("\n=== DATA ANTREAN ===\n");
    if(queueempty()){
        printf("Kosong.\n");
        return;
    }
    int idx=depan;
    for(int i=0;i<jumlahAntrean;i++){
        printf("%d | %s | %d\n", queue[idx].id, queue[idx].merek, queue[idx].stok);
        idx = (idx+1)%50;
    }
}
int stackfull(){return top == 49;}
int stackempty(){return top == -1;}
void push(rokok item){
    if(!stackfull()){
    	stack[++top]=item;
	}
}
rokok pop(){
    return stack[top--];
}
void viewstack(){
    printf("\n=== DATA STACK ===\n");
    if(stackempty()){
        printf("Kosong.\n");
        return;
    }
    for(int i=top;i>=0;i--){
        printf("%d | %s\n", stack[i].id, stack[i].merek);
    }
}
void tambah(rokok item){
    if(jumlahData<100){
    	mainStorage[jumlahData++]=item;
	}
}
void viewalldata(){
    printf("\n========================== DATA GUDANG ==========================\n");
    if(jumlahData==0){
        printf("Kosong.\n");
        return;
    }
    printf("-----------------------------------------------------------------\n");
    printf("| %-4s | %-15s | %-15s | %-6s | %-12s |\n",
           "ID", "Merek", "Tipe", "Stok", "Harga");
    printf("-----------------------------------------------------------------\n");
    for(int i=0;i<jumlahData;i++){
        printf("| %-4d | %-15s | %-15s | %-6d | Rp%-10.2f |\n", mainStorage[i].id, mainStorage[i].merek, mainStorage[i].tipe, mainStorage[i].stok, mainStorage[i].harga);
    }
    printf("-----------------------------------------------------------------\n");
}
void hapusdata(){
    int id=inputint("Masukkan ID hapus: ");
    int idx=-1;
    for(int i=0;i<jumlahData;i++){
        if(mainStorage[i].id==id){
            idx=i;
            break;
        }
    }
    if(idx==-1){
        printf("Tidak ditemukan.\n");
        return;
    }
    push(mainStorage[idx]);
    for(int i=idx;i<jumlahData-1;i++){
    	mainStorage[i]=mainStorage[i+1];
	}
    jumlahData--;
    printf("Dipindah ke stack.\n");
}
void restoredata(){
    if(stackempty()){
        printf("Stack kosong.\n");
        return;
    }
    rokok item=pop();
    tambah(item);
    printf("Data direstore.\n");
}
float totalnilai(int index){
    if(index>=jumlahData){
    	return 0;
	}
    return (mainStorage[index].stok*mainStorage[index].harga)+totalnilai(index+1);
}
int totalstok(int index){
    if(index>=jumlahData){
    	return 0;
	}
    return mainStorage[index].stok+totalstok(index+1);
}
void loadFile(){
    FILE *f=fopen(namaFile,"r");
    if(!f){
    	return;
	}
    rokok item;
    while(fscanf(f,"%d|%49[^|]|%29[^|]|%d|%f\n", &item.id,item.merek,item.tipe, &item.stok,&item.harga)==5){
        mainStorage[jumlahData++]=item;
    }
    fclose(f);
}
void saveFile(){
    FILE *f=fopen(namaFile,"w");
    if(!f){
    	return;
	}
    for(int i=0;i<jumlahData;i++){
    	fprintf(f,"%d|%s|%s|%d|%.2f\n", mainStorage[i].id, mainStorage[i].merek, mainStorage[i].tipe, mainStorage[i].stok, mainStorage[i].harga);
	}
    fclose(f);
}
int inputint(char teks[]){
    int nilai; 
	char akhir;
    while(1){
        printf("%s",teks);
        if(scanf("%d%c",&nilai,&akhir)==2 && akhir=='\n'){
        	return nilai;
		}
        printf("Input salah!\n");
        while(getchar()!='\n');
    }
}
float inputfloat(char teks[]){
    float nilai; 
	char akhir;
    while(1){
        printf("%s",teks);
        if(scanf("%f%c",&nilai,&akhir)==2 && akhir=='\n'){
        	return nilai;
		}
        printf("Input salah!\n");
        while(getchar()!='\n');
    }
}
void enter(){
    printf("\nTekan Enter...");
    getchar();
}
