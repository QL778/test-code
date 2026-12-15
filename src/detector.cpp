aa

                cv::Point2f pts1[4], pts2[4];
                lights[i].points(pts1);
                lights[j].points(pts2);
                std::vector<cv::Point2f> all;
                for(int k=0;k<4;k++) all.push_back(pts1[k]);
                for(int k=0;k<4;k++) all.push_back(pts2[k]);
                std::sort(all.begin(), all.end(), sortContourX);
                Armor a;
                a.points[0] = all[0];
                a.points[1] = all[1];
                a.points[2] = all[3];
                a.points[3] = all[2];
                a.color = 0;
                a.number = 2; // 图里蓝色是2
                armors.push_back(a);
            }
        }
    }

    // ========== 红色装甲检测 ==========
    {
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask_red, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        std::vector<cv::RotatedRect> lights;
        for (auto &cnt : contours)
        {
            double area = cv::contourArea(cnt);
            if (area < min_area) continue;
            cv::RotatedRect r = cv::minAreaRect(cnt);
            float w = r.size.width;
            float h = r.size.height;
            if (h < 1) continue;
            float ratio = w / h;
            if (ratio < min_ratio || ratio > max_ratio) continue;
            lights.push_back(r);
        }
        for (int i = 0; i < lights.size(); i++)
        {
            for (int j = i + 1; j < lights.size(); j++)
            {
                cv::Point2f c1 = lights[i].center;
                cv::Point2f c2 = lights[j].center;
                float dy = fabs(c1.y - c2.y);
                float dx = fabs(c1.x - c2.x);
                float dy = fabs(c1.y - c2.y);
                float dy = fabs(c1.y - c2.y);
                float dx = fabs(c1.x - c2.x);
                if (dy / (dx + 1e-6) > 0.22) continue;

                cv::RotatedRect l1 = lights[i];
                cv::RotatedRect l2 = lights[j];
                float angle_diff = fabs(l1.angle - l2.angle);
                if (angle_diff > 12 && angle_diff < 348) continue;
 
                float len1 = std::max(l1.size.width, l1.size.height);
                float len2 = std::max(l2.size.width, l2.size.height);
                float len_ratio = len1 / len2;
                if(len_ratio < 0.6 || len_ratio > 1.6) continue;

                cv::Point2f pts1[4], pts2[4];
                lights[i].points(pts1);
                lights[j].points(pts2);
                std::vector<cv::Point2f> all;
                for(int k=0;k<4;k++) all.push_back(pts1[k]);
                for(int k=0;k<4;k++) all.push_back(pts2[k]);
                std::sort(all.begin(), all.end(), sortContourX);
                Armor a;
                a.points[0] = all[0];
                a.points[1] = all[1];
                a.points[2] = all[3];
                a.points[3] = all[2];
                a.color = 1;
                a.number = 4; // 图里红色是4
                armors.push_back(a);
            }
        }
    }
    return armors;
}
