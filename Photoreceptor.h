#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <sstream>
#include <iomanip>

namespace neuro {

    class Photoreceptor {
    public:
        enum class Type {
            Rod,    
            Cone    
        };

    private:
        
        int id_;                     
        Type type_;                  
        std::string label_;          

        double x_;                   
        double y_;                   

        
        double sensitivity_;      //насколько сильно реагирует на свет (мкА*см^2/лк)  
        double threshold_;       //минимум, при котором рецептор вообще не реагирует   
        double max_response_;        //чтобы ток на бесконечность не уходил 

        //текущ.
        double last_intensity_;      // последняя интенсивность (лк)
        double last_current_;        // последний ток (мкА/см²)
        bool   is_active_;           // активен ли рецептор (выше порога)
        int    activation_count_;    // сколько раз срабатывал

        //История
        std::vector<double> history_intensity_;
        std::vector<double> history_current_;
        size_t max_history_size_;

        
        double adaptation_rate_;     // скорость адаптации
        double adaptation_level_;    

    public:
        
        Photoreceptor(int id, Type type, const std::string& label,
            double x, double y,
            double sensitivity,
            double threshold = 0.1,
            double max_response = 100.0,
            size_t max_history = 1000,
            double adaptation_rate = 0.01)
            : id_(id), type_(type), label_(label),
            x_(x), y_(y),
            sensitivity_(sensitivity),
            threshold_(threshold),
            max_response_(max_response),
            last_intensity_(0.0),
            last_current_(0.0),
            is_active_(false),
            activation_count_(0),
            max_history_size_(max_history),
            adaptation_rate_(adaptation_rate),
            adaptation_level_(0.0)
        {
            
            if (id < 0)
                throw std::invalid_argument("Photoreceptor: id must be non-negative");
            if (label.empty())
                throw std::invalid_argument("Photoreceptor: label must be non-empty");
            if (std::isnan(x) || std::isnan(y))
                throw std::invalid_argument("Photoreceptor: coordinates must be finite");
            if (sensitivity <= 0.0)
                throw std::invalid_argument("Photoreceptor: sensitivity must be > 0");
            if (threshold < 0.0)
                throw std::invalid_argument("Photoreceptor: threshold must be >= 0");
            if (max_response <= 0.0)
                throw std::invalid_argument("Photoreceptor: max_response must be > 0");
            if (adaptation_rate < 0.0 || adaptation_rate > 1.0)
                throw std::invalid_argument("Photoreceptor: adaptation_rate must be in [0, 1]");
        }

       
        double operator()(double intensity, double dt = 1.0) {
            if (intensity < 0.0)
                throw std::invalid_argument("Photoreceptor: intensity must be >= 0");
            if (dt <= 0.0)
                throw std::invalid_argument("Photoreceptor: dt must be > 0");

            last_intensity_ = intensity;

            
            adaptation_level_ += (intensity - adaptation_level_) * adaptation_rate_ * dt;
            double effective_sensitivity = sensitivity_ / (1.0 + adaptation_level_);

            
            // Логарифмическая зависимость (закон Вебера-Фехнера)
            double raw_current = 0.0;
            if (intensity > threshold_) {
                raw_current = effective_sensitivity * std::log(1.0 + intensity);
            }

            // Ограничение сверху
            if (raw_current > max_response_)
                raw_current = max_response_;

            last_current_ = raw_current;

            // Определение активности
            bool was_active = is_active_;
            is_active_ = (raw_current > 0.0);
            if (is_active_ && !was_active)
                activation_count_++;

            //Запись в историю
            history_intensity_.push_back(intensity);
            history_current_.push_back(raw_current);
            if (history_intensity_.size() > max_history_size_) {
                history_intensity_.erase(history_intensity_.begin());
                history_current_.erase(history_current_.begin());
            }

            return last_current_;
        }

        // =================================================================
        // Оператор [] — доступ к истории.
        //   [0] — последняя интенсивность
        //   [1] — последний ток
        //   [2] — число срабатываний
        // =================================================================
        double operator[](int index) const {
            switch (index) {
            case 0: return last_intensity_;
            case 1: return last_current_;
            case 2: return static_cast<double>(activation_count_);
            default:
                throw std::out_of_range("Photoreceptor::operator[]: index must be 0, 1 or 2");
            }
        }

        // Сравнение рецепторов по идентификатору.
        
        bool operator<(const Photoreceptor& other) const { return id_ < other.id_; }
        bool operator==(const Photoreceptor& other) const { return id_ == other.id_; }
        bool operator<=(const Photoreceptor& other) const { return id_ <= other.id_; }

        
        // Вывод в поток — человекочитаемый формат.       
        friend std::ostream& operator<<(std::ostream& os, const Photoreceptor& pr) {
            os << "Photoreceptor#" << pr.id_
                << " [" << pr.label_ << "] "
                << (pr.type_ == Type::Rod ? "(Rod)" : "(Cone)")
                << " pos=(" << pr.x_ << ", " << pr.y_ << ") "
                << "sens=" << pr.sensitivity_
                << " threshold=" << pr.threshold_
                << " last_I=" << pr.last_intensity_
                << " last_current=" << std::fixed << std::setprecision(3) << pr.last_current_
                << " active=" << (pr.is_active_ ? "yes" : "no")
                << " activations=" << pr.activation_count_;
            return os;
        }

        
        // Геттеры
        int getId() const { return id_; }
        Type getType() const { return type_; }
        const std::string& getLabel() const { return label_; }
        double getX() const { return x_; }
        double getY() const { return y_; }
        double getSensitivity() const { return sensitivity_; }
        double getThreshold() const { return threshold_; }
        double getMaxResponse() const { return max_response_; }
        double getLastIntensity() const { return last_intensity_; }
        double getLastCurrent() const { return last_current_; }
        bool isActive() const { return is_active_; }
        int getActivationCount() const { return activation_count_; }
        double getAdaptationLevel() const { return adaptation_level_; }
        size_t getHistorySize() const { return history_intensity_.size(); }

        
        // Изменение параметров
        
        void setSensitivity(double s) {
            if (s <= 0.0)
                throw std::invalid_argument("Photoreceptor: sensitivity must be > 0");
            sensitivity_ = s;
        }

        void setThreshold(double t) {
            if (t < 0.0)
                throw std::invalid_argument("Photoreceptor: threshold must be >= 0");
            threshold_ = t;
        }

        // Сброс адаптации (например, при резкой смене освещения)
        void resetAdaptation() { adaptation_level_ = 0.0; }

        // Сброс всей статистики
        void reset() {
            last_intensity_ = 0.0;
            last_current_ = 0.0;
            is_active_ = false;
            activation_count_ = 0;
            adaptation_level_ = 0.0;
            history_intensity_.clear();
            history_current_.clear();
        }

        
        // Экспорт истории в CSV
        std::string historyToCSV() const {
            std::ostringstream os;
            os << "step,intensity,current\n";
            for (size_t i = 0; i < history_intensity_.size(); ++i) {
                os << i << ","
                    << history_intensity_[i] << ","
                    << history_current_[i] << "\n";
            }
            return os.str();
        }
    };

} 

