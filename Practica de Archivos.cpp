#include <stdio.h>

//   printf("");
//   scanf("");
  

struct produc{
  int codigo;
  char descricion [50];
  float precio;
} tproducto;

void crear(){
  FILE *arch;
  arch = fopen("producto.dat", "wb");
  if(arch==NULL){
    printf("Error en la Creacion de Archivo\n\n");
  }else{
    printf("Se Creo un nuevo archivo de Binario llamado \"producto.dat\"\n");
    fclose(arch);
  }
}

void cargar(){
  FILE *arch;
  arch = fopen("producto.dat", "ab");
  if(arch != NULL){
    printf("Ingrese el Codigo del Producto\n");
    scanf(" %d", &tproducto.codigo);
    printf("Ingrese la descrion del producto\n");
    fflush(stdin);
    gets(tproducto.descricion);
    printf("Ingrese el precio del producto\n");
    scanf(" %f", &tproducto.precio);
    fwrite(&tproducto, sizeof(struct produc), 1, arch);
    printf("El producto se cargo con exito\n");
    fclose(arch);
  }else{
  printf("Error de Archivo de Producto\n");
  rewind(arch);
  fclose(arch);
  }
}

void leer(){
	FILE *arch;
	arch=fopen("producto.dat", "rb");
	if(arch != NULL){
	printf("\n\n=============== LISTADO COMPLETO DE PRODUCTOS ===============\n");
	printf("%-10s %-50s %-10s\n", "CODIGO", "DESCRIPCION", "PRECIO");
	printf("------------------------------------------------------------------\n");
	while(fread(&tproducto, sizeof(struct produc), 1, arch)==1){
	printf("%-10d %-50s %-10.2f\n", tproducto.codigo, tproducto.descricion, tproducto.precio);
	}
	}else{
		printf("Error de apertura de archivo");
	}
	fclose(arch);
}

void consulta(){
	printf("Busqueda por Codigo\n");
	int cod=0, coincidencia = 0;
	FILE *arch;
	int *ptr_cod = &tproducto.codigo;
	arch = fopen("producto.dat", "rb");
	if(arch != NULL){
		printf("Ingrese el Codigo del Producto Buscado: ");
		scanf(" %d", &cod);
		while(fread(&tproducto, sizeof(produc), 1, arch) == 1 && coincidencia != 1){
			if(*ptr_cod == cod){
				printf("\nProducto Encontrado\nDescripcion: %s \nPrecio: %2.f$", tproducto.descricion, tproducto.precio);
				coincidencia = 1;
			}else{
				printf("%-5d != %-5d\n", cod, tproducto.codigo);
			}
		}
		if(coincidencia == 0){
			printf("\nNo se encontro el Codigo buscado, consulte la lista de productos cargado\n");
		}
	}else{
		printf("Error de Apertura de Archivo");
	}
	fclose(arch);
}

modificar(){
	int *codigo = &tproducto.codigo, cod, coincidencia=0;
	char *descrip = &tproducto.descricion[0];
	float *precio = &tproducto.precio;
	
	FILE *arch;
	arch = fopen("producto.dat", "r+b");
	if(arch!=NULL){
		puts("Ingrese el codigo del producto buscado");
		fscanf(stdin, " %d", &cod);
		while(fread(&tproducto, sizeof(produc), 1, arch) == 1 && coincidencia != 1){
			if(*codigo == cod){
				puts("Producto encontrado, Ingrese el nuevo precio:");
				fscanf(stdin, " %f", precio);
				coincidencia = 1;
				fseek(arch, sizeof(produc)*-1, SEEK_CUR);
				fwrite(&tproducto, sizeof(produc), 1, arch);
			}
		}
		if(coincidencia == 0){
			puts("El producto buscado no se encuentra registrado");
		}
	}else{
		puts("Error de Apertura de archivo");
	}
	fclose(arch);
}

int main(){
  int ops;
  do{
  printf("\n\n---Menu de opciones de navegacion del sistema\n\n");
  printf("1-- Crear un archivo binario llamado \"producto.dat\"\n");
  printf("2-- Carga de Registros de tipo de Productos\n");
  printf("3-- Listado completo de productos.\n");
  printf("4-- Consultas de Productos por su Codigo.\n");
  printf("5-- Modificar el Precio de los productos.\n");
  printf("6-- Finalizar.\n\n");
  printf("Ingrese la opcion \n");
  scanf(" %d", &ops);
  switch(ops){
    case 1: crear();
      break;
    case 2: cargar();
      break;
    case 3: leer();
      break;
    case 4: consulta();
      break;
    case 5: modificar();
      break;
    case 6:
      break;
  }
  }while(ops!=6);
  printf("Cierre de Programa");
  
  return 0;
}
