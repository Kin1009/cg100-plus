cd $S/mac; T=/Volumes/Code/cg100-plus/cgos/tests
python3 edit_late.py $T/latetest.py latetest.py
sed "s#^os.chdir.*#os.chdir('$T'); sys.path.insert(0, os.getcwd())#; s#^import scratch#sys.path.insert(0, '$T'); import scratch#; s#^tmp = tempfile.mkdtemp()#tmp = '$S/mac/w'; os.makedirs(tmp, exist_ok=True)#; s#^        rc = subprocess.run(base + fl#        if os.path.exists(o): return 0, o\n&#; s#shutil.rmtree(tmp, ignore_errors=True)#pass#" latetest.py > lt_dev.py; python3 -m py_compile lt_dev.py
