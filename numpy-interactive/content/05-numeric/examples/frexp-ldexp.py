import numpy as np

values = np.array([-6.0, 0.0, 5.0])
mantissa, exponent = np.frexp(values)
rebuilt = np.ldexp(mantissa, exponent)
print(mantissa.tolist(), exponent.tolist())
print(rebuilt.tolist())
