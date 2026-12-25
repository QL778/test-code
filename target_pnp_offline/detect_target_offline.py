import cv2
import numpy as np

def order_points(pts):
    rect = np.zeros((4, 2), dtype="float32")
    s = pts.sum(axis=1)
    rect[0] = pts[np.argmin(s)]
    rect[2] = pts[np.argmax(s)]
    diff = np.diff(pts, axis=1)
    rect[1] = pts[np.argmin(diff)]
    rect[3] = pts[np.argmax(diff)]
    return rect

# 滑动滤波缓存
t_buf = []
r_buf = []
BUF_LEN = 8

def filter_tvec(tvec):
    t_buf.append(tvec.copy())
    if len(t_buf) > BUF_LEN:
        t_buf.pop(0)
    return np.mean(np.array(t_buf), axis=0)

def filter_rvec(rvec):
    r_buf.append(rvec.copy())
    if len(r_buf) > BUF_LEN:
        r_buf.pop(0)
    return np.mean(np.array(r_buf), axis=0)

img = cv2.imread("target.png")
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
_, binary = cv2.threshold(gray, 127, 255, cv2.THRESH_BINARY_INV)
cnts, _ = cv2.findContours(binary, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

board_corner = None
for c in cnts:
    peri = cv2.arcLength(c, True)
    approx = cv2.approxPolyDP(c, 0.04 * peri, True)
    if len(approx) == 4:
        board_corner = approx.reshape(4,2).astype(np.float32)
        break

if board_corner is None:
    print("没有找到外框正方形！")
else:
    img_pts = order_points(board_corner)
    # ========= 这里改成你实测的外框边长（米） =========
    side = 0.10
    obj_pts = np.array([
        [-side/2, -side/2, 0.0],
        [ side/2, -side/2, 0.0],
        [ side/2,  side/2, 0.0],
        [-side/2,  side/2, 0.0]
    ], np.float32)

    # ========= 替换成你标定得到的真实 K D =========
    K = np.array([[600, 0, 320],
                  [0, 600, 240],
                  [0, 0, 1]], dtype=np.float32)
    D = np.zeros((5,1), dtype=np.float32)

    ret, rvec_raw, tvec_raw = cv2.solvePnP(obj_pts, img_pts, K, D, flags=cv2.SOLVEPNP_IPPE)
    if ret:
        tvec = filter_tvec(tvec_raw)
        rvec = filter_rvec(rvec_raw)
        print("==== PnP滤波后结果 ====")
        print("平移 tvec (x,y,z / m):\n", tvec)
        print("旋转 rvec:\n", rvec)
        cv2.drawFrameAxes(img, K, D, rvec, tvec, 0.04)
        for p in img_pts:
            cv2.circle(img, p.astype(int), 4, (0,255,0), -1)

cv2.imwrite("offline_result.png", img)
cv2.imshow("res", img)
cv2.waitKey(0)
cv2.destroyAllWindows()
