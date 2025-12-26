// #include "spdlog/spdlog.h"
#include <cmath>

static const float g_RecMinFloat = 0.00001F; // 任意小的浮点值 
static const float g_recDegToRad = 3.14159265359F / 180.F; //角度转弧度

struct reconstructConfig
{
    // 两条射线的最小夹角 （低于改夹角将导致深度急剧抖动）
    float angThresh_deg; // 0.05
    // 射线与FOE最小夹角 (低于该值无法进行三维重建)
    float foeThresh_deg;
    // 对极平面偏差阈值
    float epiThresh_deg;

    reconstructConfig()
    {
        angThresh_deg = 0.05F;
        foeThresh_deg = 1.0F;
        epiThresh_deg = 15.0F;
    }
};

class Reconstruction3D{
    public:
        bool check_before_reconstruction(
            const float* l_FOE,
            const float* l_Ref,
            const float* l_Other,
            const float l_RefDotOther
        )
        {
            // 1.检查两条光线是否过于平行,cos在夹角计算区间单调递减，因此cos值越小，夹角越大
            float angThreshCos = cosf(m_config.angThresh_deg * g_recDegToRad);
            bool is_parallelCheckPassed = false;
            if(fabs(l_RefDotOther) < angThreshCos)
            {
                is_parallelCheckPassed = true;
            }
            // 2.检查当前 Ref射线和FOE（基线夹角）
            bool is_foeCheckPassed = false;
            float foeThreshCos = cosf(m_config.foeThresh_deg * g_recDegToRad);
            if((l_FOE != nullptr) && (l_Ref != nullptr))
            {
                float foeDotRef = dot_product(l_FOE, l_Ref);
                // 角度大于最小设定夹角或者余弦值大于该值
                if(fabs(foeDotRef) < foeThreshCos)
                {
                    is_foeCheckPassed = true;
                }
            }
            // 3.对极几何共面检查
            bool is_epiCheckPassed = false;
            float l_epiNorm[3]; //对极面的法向量
            
            //获取法向量
            cross_product(l_Other, l_FOE, l_epiNorm);
            //法向量求模
            float l_EpiDivisor = sqrtf(dot_product(l_epiNorm, l_epiNorm));
            //法向量模合法时，除以模长归一化
            if(l_EpiDivisor >= g_RecMinFloat)
            {
                l_epiNorm[0] /= l_EpiDivisor;
                l_epiNorm[1] /= l_EpiDivisor;
                l_epiNorm[2] /= l_EpiDivisor;

                // 正交的检验是对0检查，余弦为从1开始的单调递减，这里将角度阈值转换为对0检查的格式
                float epiThresh1minusCos = 1 - cosf(m_config.epiThresh_deg * g_recDegToRad);
                float l_epiDotRef = fabs(dot_product(l_epiNorm, l_Ref));
                if(l_epiDotRef < epiThresh1minusCos)
                {
                    is_epiCheckPassed = true;
                }
            }
            return is_parallelCheckPassed && is_foeCheckPassed && is_epiCheckPassed;
        }

        // 计算两个长度为3的矢量点积
        float dot_product(
            const float* const l_A,
            const float* const l_B
        )
        {
            float result = -1.0F;
            if((l_A != nullptr) && (l_B != nullptr))
            {
                result = l_A[0] * l_B[0] + l_A[1] * l_B[1] + l_A[2] * l_B[2];
            }
            return result;
        }


        // 计算两个长度为3的矢量叉积
        // a x b = [a2*b3 - a3*b2,a3*b1-a1*b3,a1*b2-a2*b1]
        void cross_product(
            const float* const l_A,
            const float* const l_B,
            float* const l_C

        )
        {
            if((l_A != nullptr) && (l_B != nullptr) && (l_C != nullptr))
            {
                l_C[0] = l_A[1] * l_B[2] - l_A[2] * l_B[1];
                l_C[1] = l_A[2] * l_B[0] - l_A[0] * l_B[2];
                l_C[2] = l_A[0] * l_B[1] - l_A[1] * l_B[0];
            }
        } 

        bool check_after_constrcution()
        {
            return true;
        }
        
    private:
        reconstructConfig m_config;
};



int main() 
{
    // spdlog::info("Welcome to spdlog!");
    // spdlog::error("Some error message with arg: {}", 1);
    
    // spdlog::warn("Easy padding in numbers like {:08d}", 12);
    // spdlog::critical("Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}", 42);
    // spdlog::info("Support for floats {:03.2f}", 1.23456);
    // spdlog::info("Positional args are {1} {0}..", "too", "supported");
    // spdlog::info("{:<30}", "left aligned");
    
    // spdlog::set_level(spdlog::level::debug); // Set *global* log level to debug
    // spdlog::debug("This message should be displayed..");    
    
    // // change log pattern
    // spdlog::set_pattern("[%H:%M:%S %z] [%n] [%^---%L---%$] [thread %t] %v");
    
    // // Compile time log levels
    // // Note that this does not change the current log level, it will only
    // // remove (depending on SPDLOG_ACTIVE_LEVEL) the call on the release code.
    // SPDLOG_TRACE("Some trace message with param {}", 42);
    // SPDLOG_DEBUG("Some debug message");
}
