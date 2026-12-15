import matplotlib.pyplot as plt
import numpy as np

s_045, ns_045 = np.loadtxt("taglie_045.dat", unpack = True)
s_05927, ns_05927 = np.loadtxt("taglie_05927.dat", unpack = True)
s_070, ns_070 = np.loadtxt("taglie_070.dat", unpack = True)


plt.figure()
plt.loglog(s_045, ns_045, label = "p=0.45")
plt.loglog(s_05927, ns_05927, label = "p=0.5927")
plt.loglog(s_070, ns_070, label = "p=0.70")
tau = 187.0 / 91.0
plt.loglog(s_05927, ns_05927[0] * (s_05927 **(-tau)), 'k--', label = r'$s^{-187/91}$')

plt.xlabel("Taglia $s$")
plt.ylabel("$n_s$")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("perc.png")
plt.show()
