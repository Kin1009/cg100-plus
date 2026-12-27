import sys,os,types
T='/Volumes/Code/cg100-plus/cgos/tests'; sys.path.insert(0,T); os.chdir(T)
f=T+'/crashhunt.py'; m=types.ModuleType('crashhunt'); m.__file__=f; sys.modules['crashhunt']=m
exec(compile(open(os.environ['S']+'/mac/crashhunt.py').read(),f,'exec'),m.__dict__)
g=T+'/v200crashtest.py'; sys.argv=[g]+sys.argv[1:]
exec(compile(open(g).read(),g,'exec'),{'__name__':'__main__','__file__':g})
