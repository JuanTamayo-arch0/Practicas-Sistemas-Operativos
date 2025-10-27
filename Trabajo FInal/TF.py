import multiprocessing
import time
import random

class Filosofo(multiprocessing.Process):
    def __init__(self, nombre, tenedor_izq, tenedor_der):
        multiprocessing.Process.__init__(self)
        self.nombre = nombre
        self.tenedor_izq = tenedor_izq
        self.tenedor_der = tenedor_der

    def run(self):
        while True:

            print(f"{self.nombre} está pensando...")
            time.sleep(3)

            print(f"{self.nombre} quiere comer...")
            self.comer()

    def comer(self):

        if self.nombre == "Filósofo 4":

            self.tenedor_der.acquire()
            print(f"{self.nombre} tomó el tenedor derecho")

            self.tenedor_izq.acquire()
            print(f"{self.nombre} tomó el tenedor izquierdo")
        else:

            self.tenedor_izq.acquire()
            print(f"{self.nombre} tomó el tenedor izquierdo")
            time.sleep(1) 
            self.tenedor_der.acquire()
            print(f"{self.nombre} tomó el tenedor derecho")

        print(f"{self.nombre} está comiendo...")
        time.sleep(3)

        self.tenedor_izq.release()
        self.tenedor_der.release()
        print(f"{self.nombre} soltó los tenedores")

if __name__ == "__main__":

    tenedores = [multiprocessing.Semaphore(1) for _ in range(5)]
    
    nombres = ["Filósofo 0", "Filósofo 1", "Filósofo 2", "Filósofo 3", "Filósofo 4"]
    
    filosofos = []
    for i in range(5):
        filosofo = Filosofo(nombres[i], tenedores[i], tenedores[(i+1)%5])
        filosofos.append(filosofo)
    
    for filosofo in filosofos:
        filosofo.start()

    for filosofo in filosofos:
        filosofo.join()