import numpy as np
import cv2
import sys

if( len(sys.argv) == 1):
    print "usage python XXXXXX.py /image/path"
    quit()

path = str(sys.argv[1])
print path
# Load an color image in grayscale
img = cv2.imread(path,0)

cv2.imshow(path,img)
cv2.waitKey(0)
cv2.destroyAllWindows()
