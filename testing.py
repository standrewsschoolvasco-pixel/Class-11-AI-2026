from skimage import io
import numpy as np

image = io.imread("C:/Users/stand/OneDrive/Desktop/School Logo White.png")   

io.imshow(image)
io.show()

print("NumPy Array Form:\n", image)
print("\nShape of image:", image.shape)
print("Data type:", image.dtype)
