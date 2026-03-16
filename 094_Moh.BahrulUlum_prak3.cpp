#include <iostream>
#include <string>
#include <cstdint>
#include <ctime>
#include <fstream>

using namespace std;

struct customer{
    string nama;
    string telp;
    string alamat;
    int umur;
    string gender;
    customer* next;
};

struct service{
    string model_mobil;
    string merek_mobil;
    string kendala;
    string montir;
    string tanggal_masuk;
    string nama_pelanggan;
    string telp_pelanggan;
    service* next;
};

struct montir{
    string nama;
    montir* next;
};

service* front_queue = NULL;
service* rear_queue = NULL;
service* done_head = NULL;
service* stack_cancel = NULL;
customer* head_customer = NULL;
montir* head_montir = NULL;

// get_tanggal
string get_tanggal(){
    time_t now = time(0);
    tm *ltm = localtime(&now);

    int day = ltm->tm_mday;
    int month = 1 + ltm->tm_mon;
    int year = 1900 + ltm->tm_year;

    return to_string(day) + "-" + to_string(month) + "-" + to_string(year);
}

// enqueue_service
void enqueue_service(service* baru){
    if(front_queue == NULL){
        front_queue = rear_queue = baru;
    }else{
        rear_queue->next = baru;
        rear_queue = baru;
    }
}

// dequeue_service
service* dequeue_service(){

    if(front_queue == NULL) return NULL;

    service* temp = front_queue;
    front_queue = front_queue->next;

    if(front_queue == NULL) rear_queue = NULL;

    temp->next = NULL;
    return temp;
}

// push_stack
void push_stack(service* data){
    data->next = stack_cancel;
    stack_cancel = data;
}

// pop_stack
service* pop_stack(){

    if(stack_cancel == NULL) return NULL;

    service* temp = stack_cancel;
    stack_cancel = stack_cancel->next;
    temp->next = NULL;

    return temp;
}

// add_done_service
void add_done_service(service* selesai){
    selesai->next = done_head;
    done_head = selesai;
}

// tampil_service_singkat
void tampil_service_singkat(){

    service* scanner = front_queue;

    cout<<"====== All Services ======\n";

    while(scanner != NULL){

        cout<<"-----------------------\n";
        cout<<"Model Mobil: "<<scanner->model_mobil<<endl;
        cout<<"Merek Mobil: "<<scanner->merek_mobil<<endl;
        cout<<"Kendala: "<<scanner->kendala<<endl;
        cout<<"Montir: "<<scanner->montir<<endl;
        cout<<"Nama Pelanggan: "<<scanner->nama_pelanggan<<endl;
        cout<<"No Telp Pelanggan: "<<scanner->telp_pelanggan<<endl;
        cout<<"-----------------------\n";

        scanner = scanner->next;
    }

    cout<<"Press enter to go back...";
    cin.get();
}

// tambah_montir
void tambah_montir(){

    string nama;
    cout<<"====== New Mechanic ======\n";
    cout<<"Masukkan Nama montir baru\n";
    cout<<"Nama: ";
    getline(cin,nama);

    montir* scanner = head_montir;

    while(scanner != NULL){
        if(scanner->nama == nama){
            cout<<"*"<<nama<<" sudah terdaftar sebagai montir*\n";
            cout<<"Press enter to go back...";
            cin.get();
            return;
        }
        scanner = scanner->next;
    }

    montir* baru = new montir();
    baru->nama = nama;
    baru->next = head_montir;
    head_montir = baru;

    cout<<"*"<<nama<<" telah ditambahkan ke daftar montir*\n";
    cout<<"Press enter to go back...";
    cin.get();
}

// pilih_montir
string pilih_montir(){

    montir* scanner = head_montir;

    int i = 1;

    while(scanner != NULL){
        cout<<i<<". "<<scanner->nama<<endl;
        scanner = scanner->next;
        i++;
    }

    cout<<"Pilihan: ";
    int pilih;
    cin>>pilih;
    cin.ignore();

    scanner = head_montir;
    i = 1;

    while(scanner != NULL){

        if(i == pilih){
            return scanner->nama;
        }

        scanner = scanner->next;
        i++;
    }

    return "";
}

// booking_service
void booking_service(string nama,string telp){

    service* baru = new service();

    cout<<"====== New Service ======\n";

    cout<<"Model Mobil: ";
    getline(cin,baru->model_mobil);

    cout<<"Merek Mobil: ";
    getline(cin,baru->merek_mobil);

    cout<<"Kendala: ";
    getline(cin,baru->kendala);

    cout<<"Tanggal Masuk Bengkel: ";
    getline(cin,baru->tanggal_masuk);

    cout<<"Pilih Montir:\n";
    baru->montir = pilih_montir();

    baru->nama_pelanggan = nama;
    baru->telp_pelanggan = telp;

    baru->next = NULL;

    enqueue_service(baru);

    int antrian = 1;
    service* scanner = front_queue;

    while(scanner != baru){
        antrian++;
        scanner = scanner->next;
    }

    cout<<"*Servis sudah tercatat, nomor antrian anda adalah: "<<antrian<<"*\n";

    cout<<"Press enter to go back...";
    cin.get();
}

// antrian_customer
void antrian_customer(string nama){

    service* scanner = front_queue;

    int posisi = 1;

    cout<<"====== All Services ======\n";

    while(scanner != NULL){

        cout<<"-----------------------\n";
        cout<<"Model Mobil: "<<scanner->model_mobil<<endl;
        cout<<"Merek Mobil: "<<scanner->merek_mobil<<endl;
        cout<<"Kendala: "<<scanner->kendala<<endl;
        cout<<"Montir: "<<scanner->montir<<endl;
        cout<<"Nama Pelanggan: "<<scanner->nama_pelanggan<<endl;
        cout<<"No Telp Pelanggan: "<<scanner->telp_pelanggan<<endl;
        cout<<"-----------------------\n";

        if(scanner->nama_pelanggan == nama){
            cout<<"Servis "<<scanner->model_mobil<<" Anda berada di antrian ke-"<<posisi<<endl;
        }

        posisi++;
        scanner = scanner->next;
    }

    cout<<"Press enter to go back...";
    cin.get();
}

// cancel_service
void cancel_service(string nama){

    service* scanner = front_queue;
    service* prev = NULL;

    int i = 1;

    service* daftar[100];
    int total = 0;

    while(scanner != NULL){

        if(scanner->nama_pelanggan == nama){
            cout<<i<<". "<<scanner->model_mobil<<" - "<<scanner->kendala<<endl;
            daftar[total++] = scanner;
            i++;
        }

        scanner = scanner->next;
    }

    if(total == 0){
        cout<<"Tidak ada servis.\n";
        cin.get();
        return;
    }

    cout<<"Pilih Mobil yang ingin dibatalkan: ";
    int pilih;
    cin>>pilih;
    cin.ignore();

    service* target = daftar[pilih-1];

    scanner = front_queue;
    prev = NULL;

    while(scanner != NULL){

        if(scanner == target){

            if(prev == NULL){
                front_queue = scanner->next;
            }else{
                prev->next = scanner->next;
            }

            if(scanner == rear_queue){
                rear_queue = prev;
            }

            scanner->next = NULL;
            push_stack(scanner);

            cout<<"*Servis "<<scanner->model_mobil<<" telah dibatalkan*\n";
            break;
        }

        prev = scanner;
        scanner = scanner->next;
    }

    cout<<"Press enter to go back...";
    cin.get();
}

// undo_cancel
void undo_cancel(){

    service* data = pop_stack();

    if(data == NULL){
        cout<<"Tidak ada pembatalan.\n";
        cin.get();
        return;
    }

    string pilih;

    cout<<"====== Booking Kembali Service ======\n";

    cout<<"Model Mobil: "<<data->model_mobil<<endl;
    cout<<"Merek Mobil: "<<data->merek_mobil<<endl;
    cout<<"Kendala: "<<data->kendala<<endl;
    cout<<"Montir: "<<data->montir<<endl;

    cout<<"Apakah anda ingin membooking kembali servis ini? (yes/no): ";
    getline(cin,pilih);

    if(pilih == "yes"){

        cout<<"Apakah ingin di reschedule? input (-) jika tidak\n";
        cout<<"Tanggal Lama: "<<data->tanggal_masuk<<endl;
        cout<<"Tanggal Baru: ";
        string baru;
        getline(cin,baru);

        if(baru != "-"){
            data->tanggal_masuk = baru;
        }

        enqueue_service(data);

        cout<<"*Servis "<<data->model_mobil<<" telah dibooking kembali*\n";
    }

    cout<<"Press enter to go back...";
    cin.get();
}

// riwayat_service
void riwayat_service(string nama){

    service* scanner = done_head;

    cout<<"====== Riwayat Servis Anda ======\n";

    while(scanner != NULL){

        if(scanner->nama_pelanggan == nama){

            cout<<"====== Service ======\n";
            cout<<"Model Mobil: "<<scanner->model_mobil<<endl;
            cout<<"Merek Mobil: "<<scanner->merek_mobil<<endl;
            cout<<"Kendala: "<<scanner->kendala<<endl;
            cout<<"Montir: "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk: "<<scanner->tanggal_masuk<<endl;
            cout<<"=========================\n";
        }

        scanner = scanner->next;
    }

    cout<<"Press enter to go back...";
    cin.get();
}

// selesaikan_pekerjaan
void selesaikan_pekerjaan(){

    service* job = dequeue_service();

    if(job == NULL){
        cout<<"Tidak ada servis.\n";
        cin.get();
        return;
    }

    cout<<"Model Mobil: "<<job->model_mobil<<endl;

    string selesai;

    cout<<"Apakah servis ini sudah selesai? (yes/no): ";
    getline(cin,selesai);

    if(selesai == "yes"){
        add_done_service(job);
    }else{
        enqueue_service(job);
    }
}

int main(){

    while(true){

        cout<<"====== Welcome To Garasi Suby ======\n";

        string nama;
        string telp;

        cout<<"Nama: ";
        getline(cin,nama);

        if(nama == "adminacces8008"){

            while(true){

                cout<<"====== Welcome to Lognuts ======\n";
                cout<<"1. Servis\n";
                cout<<"2. Pelanggan Baru\n";
                cout<<"3. Montir Baru\n";
                cout<<"4. Keluar\n";
                cout<<"Pilihan: ";

                string admin;
                getline(cin,admin);

                if(admin == "1"){

                    cout<<"1. Semua Servis\n";
                    cout<<"2. Selesaikan Pekerjaan\n";
                    cout<<"Pilihan: ";

                    string s;
                    getline(cin,s);

                    if(s == "1") tampil_service_singkat();
                    if(s == "2") selesaikan_pekerjaan();
                }

                else if(admin == "3"){
                    tambah_montir();
                }

                else if(admin == "4"){
                    break;
                }
            }
        }

        cout<<"No Telp: ";
        getline(cin,telp);

        while(true){

            cout<<"====== Welcome "<<nama<<" ======\n";
            cout<<"1. Antrian Anda\n";
            cout<<"2. Booking Servis\n";
            cout<<"3. Batalkan Servis\n";
            cout<<"4. Undo Pembatalan\n";
            cout<<"5. Riwayat Servis\n";
            cout<<"6. Keluar\n";
            cout<<"Pilihan: ";

            string pilih;
            getline(cin,pilih);

            if(pilih == "1") antrian_customer(nama);
            else if(pilih == "2") booking_service(nama,telp);
            else if(pilih == "3") cancel_service(nama);
            else if(pilih == "4") undo_cancel();
            else if(pilih == "5") riwayat_service(nama);
            else if(pilih == "6") break;
        }
    }

    return 0;
}