echo "Ejecutando pruebas con OpenMP (hilos: ${OMP_NUM_THREADS:-automatico})..."
for ((j=1; j<=10; j++)); do
    for i in 800 1000 2000 4000 6000 8000; do
        ./matricesopenmp2 "$i" >> timeopenmp2.doc
    done
done
 
echo "Finalizado. Resultados en timeopenmp2.doc"