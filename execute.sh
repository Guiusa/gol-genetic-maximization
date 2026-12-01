zero_fill ()
{
    # print the number as a string with a given number of leading zeros
    printf "%0$1d\\n" "$2"
}

EXP_LB=1
EXP_UB=10

ROWS=50
COLS=50
INDS=10
ITERS=500
GENS=500

FILEBASE="mutacao025"

echo "Running experiments ${EXP_LB} to ${EXP_UB}..."
for i in $(seq $EXP_LB $EXP_UB)
do
    echo "./auto.sh $ROWS $COLS $INDS $ITERS $GENS ${FILEBASE}_$(zero_fill 2 $i)"
    ./auto.sh $ROWS $COLS $INDS $ITERS $GENS ${FILEBASE}_$(zero_fill 2 $i)
done

echo ""
echo "Generating graphs..."
for file in $(ls experiments/graphlog/graphlog_${FILEBASE}*)
do 
    CUR=$(basename $file .txt)
    echo "Generating graph for $file"
    python3 genGraph.py experiments/graphs/${CUR}.png < $file
done
