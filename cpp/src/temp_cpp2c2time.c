#include <stdio.h> 
#include <stdlib.h>

static int s_count = 0;

typedef void (*display_t)(void *const);
typedef void (*dtor_t)(void *const);

static void print_count(void)
{
    printf("s_count: %d\n", s_count);
}

typedef enum
{
    dtor = 0,
    display = 1,
    wash = 3
} func_idx_e;

typedef struct PublicTransport 
{
    const void** m_vptr;
    int m_license_plate;
} public_transport_t;

void PublicTransport_ctor(public_transport_t *const this);
void PublicTransport_dtor(public_transport_t *const this);
void PublicTransport_cctor(public_transport_t *const this, public_transport_t const *other);
void PublicTransport_display(public_transport_t *const this);
int PublicTransport_get_ID(public_transport_t *const this);

static void PublicTransport_print_count(void);

void* public_transport_vt[3] = 
{
    PublicTransport_dtor,
    PublicTransport_display
};

void PublicTransport_ctor(public_transport_t *const this)
{
    this->m_vptr = public_transport_vt;
    this->m_license_plate = ++s_count;    
    printf("PublicTransport::Ctor()%d\n", this->m_license_plate);
}

void PublicTransport_dtor(public_transport_t *const this)
{
    --s_count;
    printf("PublicTransport::Dtor()%d\n", this->m_license_plate);
}

void PublicTransport_cctor(public_transport_t *const this, public_transport_t const *other)
{
    this->m_vptr = public_transport_vt;
    this->m_license_plate = ++s_count;
    printf("PublicTransport::CCtor() %d\n", this->m_license_plate);   
}

void PublicTransport_display(public_transport_t *const this)
{
    printf("PublicTransport::display(): %d\n", this->m_license_plate);
}

int PublicTransport_get_ID(public_transport_t *const this)
{
    return this->m_license_plate;
}


// static void PublicTransport_print_count(void)
// {
//     printf("s_count: %d\n", s_count);
// }

/* --------------------- Minibus --------------------- */

typedef struct Minibus
{
    public_transport_t m_public_transport;
    /* void** m_vptr; */
    int m_numSeats;
} minibus_t;

void Minibus_ctor(minibus_t *const this);
void Minibus_cctor(minibus_t *const this,  minibus_t *const other);
void Minibus_dtor(public_transport_t *const this);
void Minibus_display(public_transport_t *const this);
void Minibus_wash(minibus_t *const this, int minutes);

void* minibus_vt[3] = 
{
    Minibus_dtor,
    Minibus_display,
    Minibus_wash
};

void Minibus_ctor(minibus_t *const this)
{
    // PublicTransport_ctor(&(this->m_public_transport));
    PublicTransport_ctor(this);
    /* this->m_vptr = minibus_vt; */
    *(void**)this = minibus_vt;

    this->m_numSeats = 20;
    printf("Minibus::Ctor()\n");
}

void Minibus_cctor(minibus_t *const this, minibus_t *const other)
{
    PublicTransport_cctor(this, other);
    /* this->m_vptr = minibus_vt; */
    *(void**)this = minibus_vt;

    this->m_numSeats = other->m_numSeats;
    printf("Minibus::CCtor()\n");
}

void Minibus_dtor(public_transport_t *const this)
{
    /* this->m_vptr = public_transport_vt; */
    *(void**)this = minibus_vt;

    printf("Minibus::Dtor()\n");
    PublicTransport_dtor(this);
}

void Minibus_display(public_transport_t *const this)
{
    printf("Minibus::display() ID:%d", PublicTransport_get_ID(this));
    printf(" num seats:%d\n", ((minibus_t*)this)->m_numSeats);
}

void Minibus_wash(minibus_t *const this, int minutes)
{
    printf("Minibus::wash(%d) ID:%d\n", minutes, PublicTransport_get_ID(this));
}
/* --------------------- Minibus --------------------- */
typedef void (*wash_t)(minibus_t *const , int );

typedef struct ArmyMinibus
{
    /* void** m_vptr; */
    minibus_t m_minibus;
} army_minibus_t;


void ArmyMinibus_ctor(army_minibus_t *const this);
void ArmyMinibus_cctor(army_minibus_t *const this,  army_minibus_t *const other);
void ArmyMinibus_dtor(public_transport_t *const this);

void* army_minibus_vt[3] = 
{
    ArmyMinibus_dtor,
    Minibus_display,
    Minibus_wash
};

void ArmyMinibus_ctor(army_minibus_t *const this)
{
    Minibus_ctor(this);
    *(void**)this = army_minibus_vt;

    printf("ArmyMinibus::Ctor()\n");
}

void ArmyMinibus_cctor(army_minibus_t *const this,  army_minibus_t *const other)
{
    Minibus_cctor(this, other);
    *(void**)this = army_minibus_vt;

    printf("ArmyMinibus::CCtor()\n");
}

void ArmyMinibus_dtor(public_transport_t *const this)
{
    *(void**)this = army_minibus_vt;
    printf("ArmyMinibus::Dtor()\n");
    Minibus_dtor(this);
}

/* --------------------- Taxi --------------------- */

typedef struct Taxi
{
    public_transport_t m_public_transport;
} taxi_t;

void Taxi_ctor(taxi_t *const this);
void Taxi_cctor(taxi_t *const this, taxi_t const* other);
void Taxi_dtor(taxi_t *const this);
void Taxi_display(taxi_t *const this);

void* taxi_vt[2] =
{
    Taxi_dtor,
    Taxi_display
};

void Taxi_ctor(taxi_t *const this)
{
    PublicTransport_ctor(this);
    *(void**)this = taxi_vt;

    printf("Taxi::Ctor()\n");
}

void Taxi_cctor(taxi_t *const this, taxi_t const* other)
{
    PublicTransport_cctor(this, other);
    *(void**)this = taxi_vt;
    printf("Taxi::CCtor()\n");
}

void Taxi_dtor(taxi_t *const this)
{
    *(void**)this = taxi_vt;
    printf("Taxi::Dtor()\n");
    PublicTransport_dtor(this);
}

void Taxi_display(taxi_t *const this)
{
    printf("Taxi::display() ID:%d\n", PublicTransport_get_ID(this));
}

/* --------------------- Public Convoy --------------------- */

typedef struct PublicConvoy
{
    public_transport_t m_public_transport;
    
    public_transport_t* m_pt1;
    public_transport_t* m_pt2;
    minibus_t m_m;
    taxi_t m_t;
    int m_numSeats;
} public_convoy_t;

void PublicConvoy_ctor(public_convoy_t *const this);
void PublicConvoy_cctor(public_convoy_t *const this,  public_convoy_t *const other);
void PublicConvoy_dtor(public_transport_t *const this);
void PublicConvoy_display(public_transport_t *const this);


void* public_convot_vt[2] = 
{
    PublicConvoy_dtor,
    PublicConvoy_display
};

void PublicConvoy_ctor(public_convoy_t *const this)
{
    //base
    //vtable
    //this cctor

    PublicTransport_ctor(this);
    *(void**)this = public_convot_vt;
    
    this->m_pt1 = malloc(sizeof(minibus_t));
    Minibus_ctor(this->m_pt1);
    
    this->m_pt2 = malloc(sizeof(taxi_t));
    Taxi_ctor(this->m_pt2);

    Minibus_ctor(&(this->m_m));
    Taxi_ctor(&(this->m_t));
    printf("PublicConvoy::Ctor()\n");
}

void PublicConvoy_cctor(public_convoy_t *const this,  public_convoy_t *const other)
{
    // base cctor
    // vptr
    // this cctor
    PublicTransport_cctor(this, other);
    *(void**)this = public_convot_vt;
    
    this->m_pt1 = malloc(sizeof(minibus_t));
    Minibus_cctor(this->m_pt1, other->m_pt1);

    this->m_pt2 = malloc(sizeof(taxi_t));
    Taxi_cctor(this->m_pt2, other->m_pt2);

    Minibus_cctor(&(this->m_m), &(other->m_m));
    Taxi_cctor(&(this->m_t), &(other->m_t));
    printf("PublicConvoy::CCtor()\n");
    
}

void PublicConvoy_dtor(public_transport_t *const this)
{
    public_convoy_t* this_temp  = (public_convoy_t*)this;
    // vtabpe
    void** vtable = this->m_vptr;
    // this dtor
    printf("PublicConvoy::Dtor()\n");

    Minibus_dtor(this_temp->m_pt1);
    Taxi_dtor(this_temp->m_pt2);
    Taxi_dtor(&(this_temp->m_t));
    Minibus_dtor(&(this_temp->m_m));
    free(((public_convoy_t*)this_temp)->m_pt1);
    free(((public_convoy_t*)this_temp)->m_pt2);
    // base dtor
    PublicTransport_dtor(this);
}

void PublicConvoy_display(public_transport_t *const this)
{
    public_convoy_t* this_temp  = (public_convoy_t*)this;

    void** minibus_vptr = this_temp->m_pt1->m_vptr;
    void** taxi_vptr = this_temp->m_pt2->m_vptr;
    
    display_t minibus_display = minibus_vptr[1];
    display_t taxi_display = taxi_vptr[1];

    minibus_display(this_temp->m_pt1);
    taxi_display(this_temp->m_pt2);
    Minibus_display(&(this_temp->m_m));
    Taxi_display(&(this_temp->m_t));
}

/* --------------------- SpecialTaxi --------------------- */

typedef struct SpecialTaxi
{
    taxi_t m_taxi;
} SpecialTaxi_t;

void SpecialTaxi_ctor(SpecialTaxi_t *const this);
void SpecialTaxi_cctor(SpecialTaxi_t *const this, SpecialTaxi_t const* other);
void SpecialTaxi_dtor(SpecialTaxi_t *const this);
void SpecialTaxi_display(SpecialTaxi_t *const this);

void* special_taxi_vt[2] =
{
    SpecialTaxi_dtor,
    SpecialTaxi_display
};

void SpecialTaxi_ctor(SpecialTaxi_t *const this)
{
    Taxi_ctor(this);
        *(void**)this = special_taxi_vt;

    printf("SpecialTaxi::Ctor()\n");
}

void SpecialTaxi_cctor(SpecialTaxi_t *const this, SpecialTaxi_t const* other)
{
    Taxi_cctor(this, other);
    *(void**)this = special_taxi_vt;
    printf("SpecialTaxi::CCtor()\n");
}

void SpecialTaxi_dtor(SpecialTaxi_t *const this)
{
        *(void**)this = special_taxi_vt;
    printf("SpecialTaxi::Dtor()\n");
    Taxi_dtor(this);
}

void SpecialTaxi_display(SpecialTaxi_t *const this)
{
    printf("SpecialTaxi::display() ID: %d\n", PublicTransport_get_ID(this));
}
/* --------------------- General functions --------------------- */



void pt_print_info(public_transport_t* a)
{
    ((display_t)(a->m_vptr)[1])(a);

}
void print_info(minibus_t* m)
{
    ((wash_t)(m->m_public_transport.m_vptr)[2])(m, 3);
}

public_transport_t int_print_info(int i)
{
    minibus_t obj;
    public_transport_t result;
    Minibus_ctor(&obj);
    printf("print_info(int i)\n");
    

    /* ((display_t)(obj.m_public_transport.m_vptr)[1])(&obj); */
    Minibus_display(&obj);
    PublicTransport_cctor(&result,&obj);
    Minibus_dtor(&obj);
    return result;
}

void taxi_display(taxi_t* s)
{
    taxi_t temp;
    // Taxi_ctor(&temp);
    Taxi_cctor(&temp, s);
    Taxi_display(&temp);
    Taxi_dtor(&temp);
}

int max_func_int(int a, int b)
{
    return a < b ? b : a;
}

/* --------------------- main --------------------- */
int main()
{
    minibus_t m;
    public_transport_t temp1;
    public_transport_t* arr[3];
    public_transport_t arr1[3];
    minibus_t minibus_temp2;
    taxi_t taxi_temp3;
    public_transport_t pt_temp4;

    int i = 0;
    Minibus_ctor(&m);
    print_info(&m);
    temp1 = int_print_info(3);
    PublicTransport_display(&temp1);
    PublicTransport_dtor(&temp1);
    
    arr[0] = malloc(sizeof(minibus_t));
    Minibus_ctor((minibus_t*)arr[0]);
    
    arr[1] = malloc(sizeof(taxi_t));
    Taxi_ctor((taxi_t*)arr[1]);
    
    arr[2] = malloc(sizeof(minibus_t));
    Minibus_ctor((minibus_t*)arr[2]);

    for (i = 0; i < 3; ++i) 
    {
        ((display_t)(arr[i]->m_vptr)[1])(arr[i]);
    }
    
    for (i = 0; i < 3; ++i) 
    {
        
        ((dtor_t)(arr[i]->m_vptr)[0])(arr[i]);
    }
    
    Minibus_ctor(&minibus_temp2);
    PublicTransport_cctor(&arr1[0], &minibus_temp2);

    Taxi_ctor(&taxi_temp3);
    PublicTransport_cctor(&arr1[1], &taxi_temp3);
    
    PublicTransport_ctor(&arr1[2]);

    Taxi_dtor(&taxi_temp3);
    Minibus_dtor(&minibus_temp2);
    
    for(i = 0; i < 3; ++i)
    {
        PublicTransport_display(&arr1[i]);
    }
    
    pt_print_info(&arr1[0]);
    
    print_count();
    minibus_t m2;
    Minibus_ctor(&m2);
    print_count();
    
    minibus_t arr3[4];
    for (i = 0; i < 4; i++)
    {
        Minibus_ctor(&arr3[i]);
    }

    taxi_t* arr4 = malloc(4 * sizeof(taxi_t));
    for (i = 0; i < 4; ++i)
    {
        Taxi_ctor(&arr4[i]);
        
    }

    for (i = 0; i < 4; ++i)
    {
        void** vtable = arr4[i].m_public_transport.m_vptr;
        dtor_t func = (dtor_t)vtable[0];
        func(&arr4[3-i]);
    }
    free(arr4);
    
    printf("%d\n",max_func_int(1,2));
    printf("%d\n",max_func_int(1,2.0f));
    
    SpecialTaxi_t st;
    SpecialTaxi_ctor(&st);
    
    taxi_display((taxi_t*)&st);
    

    
    public_convoy_t ts1_temp;
    public_convoy_t ts1_temp2;
    public_convoy_t* ts1 = malloc(sizeof(public_convot_vt));
    public_convoy_t* ts2 = malloc(sizeof(public_convot_vt));
    
    PublicConvoy_ctor(&ts1_temp);
    ts1 = &ts1_temp;
    
    // PublicConvoy_ctor(&ts1_temp2);
    PublicConvoy_cctor(&ts1_temp2, ts1);
    ts2 = &ts1_temp2;
    PublicConvoy_display(ts1);
    PublicConvoy_display(ts2);
    PublicConvoy_dtor(ts1);
    PublicConvoy_display(ts2);
    PublicConvoy_dtor(ts2);
    
    army_minibus_t* army_minibus = malloc(sizeof(army_minibus_t));
    ArmyMinibus_ctor(army_minibus);
    
    
    ((display_t)(army_minibus->m_minibus.m_public_transport.m_vptr)[1])(army_minibus);
    ((wash_t)(army_minibus->m_minibus.m_public_transport.m_vptr)[2])(army_minibus, 5);
    ((dtor_t)(army_minibus->m_minibus.m_public_transport.m_vptr)[0])(army_minibus);
    free(army_minibus);


    SpecialTaxi_dtor((public_transport_t*)&st);
    for (i = 0; i < 4; i++)
    {
        Minibus_dtor((public_transport_t*)&arr3[3-i]);
    }

    Minibus_dtor((public_transport_t*)&m2);
    PublicTransport_dtor(&arr1[2]);
    PublicTransport_dtor(&arr1[1]);
    PublicTransport_dtor(&arr1[0]);

    Minibus_dtor((public_transport_t*)&m);

    return 0;
}








/* --------------------- aaaaaaa --------------------- */
/* --------------------- aaaaaaa --------------------- */
/* --------------------- aaaaaaa --------------------- */
/* --------------------- aaaaaaa --------------------- */

