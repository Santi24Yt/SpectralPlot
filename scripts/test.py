import serial
import serial.tools.list_ports
import time

import numpy as np
import matplotlib.pyplot as plt


ports = serial.tools.list_ports.comports()
# print(list(map(lambda e: e.device, ports)))

# sergrbl = serial.Serial("/dev/ttyACM0", 115200)
# seroth = serial.Serial("/dev/ttyACM1", 115200)

xpix = 100
ypix = 100

nfreq = 100

umppx = 50
um = 0.001

mms = 80

step = umppx * um

x = 0.0
y = 0.0

v_img = np.zeros((xpix, ypix))
s_img = np.zeros((xpix, ypix, nfreq))

print(f"x max: {umppx*um*xpix}, y max: {umppx*um*xpix}")
input("Enter para proceder")

# if sergrbl and sergrbl.is_open and seroth and seroth.is_open:
if True:
  # sergrbl.write("G0 X0 Y0\n".encode())
  for j in range(ypix):
    for i in range(xpix):
      comm = f"G1 X{x:.6f} Y{y:.6f} F{min(mms, 80.0):.2f}\n"
      # sergrbl.write(comm.encode())
      # seroth.write("r".encode())
      # v_vals = np.frombuffer(seroth.read_until(), dtype=np.float32)
      v_vals = np.random.default_rng().random((100), np.float32)
      v_img[j][i] = v_vals.mean()
      s_vals = np.random.default_rng().random((nfreq), np.float32)
      s_img[j][i] = s_vals
      # time.sleep(0.01)
      # print(comm)
      x += step
    x = 0.0
    y += step
    # sergrbl.write(f"G0 X{x:.6f} Y{y:.6f}\n".encode())

  # sergrbl.write("G0 X0 Y0\n".encode())

# print(v_img)

# sergrbl.close()

def disp(img, ejes=True):
  plt.imshow(img, vmin=img.min(), vmax=img.max())

  if not ejes:
    plt.axis("off")

  plt.tight_layout(pad=0)

  return plt.show(block=False)

def surf(img):
  surf_slic(img, img.min(), img.max())

def surf_slic(img, min, max):
  fig, ax = plt.subplots(subplot_kw={"projection": "3d"})
  immin = img.min()
  immax = img.max()
  ax.set_zlim(immin, immax)

  img = np.pad(img, 1, mode="constant", constant_values=0)
  img = img.clip(min,max)

  h, w = img.shape

  X, Y = np.meshgrid(np.arange(-1, w-1), np.arange(-1, h-1))
  colors = plt.cm.gray((img - immin) / (immax - immin))

  ax.plot_surface(X, Y, img, facecolors=colors, shade=False)
  # ax.plot_wireframe(X, Y, img, color="w", linewidth=0.3)
  ax.view_init(90, -90)
  ax.invert_yaxis()


  plt.tight_layout(pad=0)

  return plt.show(block=False)

plt.rcParams["image.cmap"] = "gray"
plt.figure()
disp(v_img)

surf(v_img)
surf_slic(v_img, 0.3, 0.5)
surf_slic(v_img, 0.0, 0.4)

# plt.rcParams["image.cmap"] = "viridis"
# plt.figure()
# disp(s_img)


input("Enter para salir")