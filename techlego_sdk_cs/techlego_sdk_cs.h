#pragma once

namespace sri = System::Runtime::InteropServices;
namespace scg = System::Collections::Generic;


#define TECHLEGO_BIN_VECTOR_VIEW(manage_type, native_type, wrapper_name) \
public value struct wrapper_name\
{\
    bin::vector<native_type>* m_native_vector;\
	void swap(wrapper_name^ v)\
	{\
		auto bk = m_native_vector;\
		m_native_vector = v->m_native_vector;\
		v->m_native_vector = bk;\
	}\
    void push_back(manage_type value)\
	{\
		m_native_vector->emplace_back(*value.m_p);\
    }\
    manage_type get_by_index(size_t index)\
    {\
        auto& v = (*m_native_vector)[index];\
		return { &v }; \
    }\
    size_t size()\
	{\
        return m_native_vector->m_size;\
    }\
    array<manage_type>^ to_array()\
	{\
        array<manage_type>^ managed_array = gcnew array<manage_type>(int(m_native_vector->m_size));\
        for (size_t i = 0; i < m_native_vector->m_size; ++i)\
		{\
			auto& v = (*m_native_vector)[i];\
			managed_array[int(i)] = {&v};\
			/*managed_array[int(i)] = reinterpret_cast<manage_type&>((*m_native_vector)[i]);*/\
        }\
        return managed_array;\
    }\
    scg::List<manage_type>^ to_list()\
	{\
        scg::List<manage_type>^ managed_list = gcnew scg::List<manage_type>(int(m_native_vector->m_size));\
        for (size_t i = 0; i < m_native_vector->m_size; ++i)\
		{\
			auto& v = (*m_native_vector)[i];\
			managed_list->Add({&v});\
			/*managed_list->Add(reinterpret_cast<manage_type&>((*m_native_vector)[i]));*/\
		}\
        return managed_list;\
    }\
};


#define TECHLEGO_BIN_VECTOR(manage_type, native_type, wrapper_name) \
public ref struct wrapper_name\
{\
    bin::vector<native_type>* m_native_vector;\
    wrapper_name()\
	{\
		m_native_vector = new bin::vector<native_type>;\
    }\
	wrapper_name(size_t size)\
	{\
		m_native_vector = new bin::vector<native_type>(size);\
	}\
	wrapper_name(wrapper_name^ v)\
	{\
		m_native_vector = new bin::vector<native_type>(*v->m_native_vector);\
	}\
    ~wrapper_name()\
	{\
        this->!wrapper_name();\
    }\
    !wrapper_name()\
	{\
        delete m_native_vector;\
        m_native_vector = nullptr;\
    }\
	 /* 添加一个方法，返回子宏生成的视图类型实例 */ \
    wrapper_name##_view GetView() \
    { \
        wrapper_name##_view view; \
        view.m_native_vector = m_native_vector; \
        return view; \
    } \
};


#define TECHLEGO_BIN_VECTOR_NO_POINTER(manage_type, native_type, wrapper_name) \
public ref struct wrapper_name\
{\
    bin::vector<native_type>* m_native_vector;\
    wrapper_name()\
	{\
		assert(sizeof(manage_type) == sizeof(native_type));/*需要确保二进制结构一致*/\
		m_native_vector = new bin::vector<native_type>;\
    }\
	wrapper_name(size_t size)\
	{\
		m_native_vector = new bin::vector<native_type>(size);\
	}\
	wrapper_name(wrapper_name^ v)\
	{\
		m_native_vector = new bin::vector<native_type>(*v->m_native_vector);\
	}\
	void swap(wrapper_name^ v)\
	{\
		auto bk = m_native_vector;\
		m_native_vector = v->m_native_vector;\
		v->m_native_vector = bk;\
	}\
    ~wrapper_name()\
	{\
        this->!wrapper_name();\
    }\
    !wrapper_name()\
	{\
        delete m_native_vector;\
        m_native_vector = nullptr;\
    }\
    void push_back(manage_type% value)\
	{\
        pin_ptr<manage_type> p = &value;\
		m_native_vector->emplace_back(reinterpret_cast<native_type&>(*p));\
    }\
    manage_type% get_by_index(size_t index)\
    {\
        auto& v = (*m_native_vector)[index];\
        return *reinterpret_cast<manage_type*>(&v);\
    }\
    size_t size()\
	{\
        return m_native_vector->m_size;\
    }\
    array<manage_type>^ to_array()\
	{\
        array<manage_type>^ managed_array = gcnew array<manage_type>(int(m_native_vector->m_size));\
        for (size_t i = 0; i < m_native_vector->m_size; ++i)\
		{\
			managed_array[int(i)] = reinterpret_cast<manage_type&>((*m_native_vector)[i]);\
        }\
        return managed_array;\
    }\
    scg::List<manage_type>^ to_list()\
	{\
        scg::List<manage_type>^ managed_list = gcnew scg::List<manage_type>(int(m_native_vector->m_size));\
        for (size_t i = 0; i < m_native_vector->m_size; ++i)\
		{\
			managed_list->Add(reinterpret_cast<manage_type&>((*m_native_vector)[i]));\
		}\
        return managed_list;\
    }\
};

namespace techlego_cs
{
	value struct h_scan3d_client;
	value struct h_image_info;
	ref struct rotate_3d;
	ref struct vector_h_coordinate;
	ref struct pose_3d;
	value struct pose_3d_view;
	value struct h_base_object;
	value struct pos3d_view;
	ref struct pos3d;
	value struct pos6d_view;
	ref struct pos6d;
	value struct camera_para2_view;
	ref struct camera_para2;
	value struct hand_eye_input_view;
	ref struct hand_eye_input;
	value struct h_buffer;
	value struct h_point_info;
	value struct h_mark_info;
	value struct h_remove_overlap;
	value struct h_mesh;
	value struct h_feature_align_correct_parameters;
	value struct h_collect_parameters;
	value struct h_sensitivity_param;
	value struct h_coordinate;
	value struct h_pt_cloud;
	value struct h_binding_objects;
	value struct h_tree_3f;
	enum class WSS;

	public enum struct robot_type :unsigned char
	{
		/// <summary>
		/// ABB机器人
		/// </summary>
		m_abb = techlego::robot_type::m_abb,
		/// <summary>
		/// UR机器人
		/// </summary>
		m_ur = techlego::robot_type::m_ur,
		/// <summary>
		/// 自定义机器人,会调用机器人插件
		/// </summary>
		m_techlego = techlego::robot_type::m_techlego,
		/// <summary>
		/// 新松机器人
		/// </summary>
		m_siasun = techlego::robot_type::m_siasun,
		/// <summary>
		/// 华数机器人
		/// </summary>
		m_huashu = techlego::robot_type::m_huashu,
		/// <summary>
		/// 遨博机器人
		/// </summary>
		m_aubo = techlego::robot_type::m_aubo,
		/// <summary>
		/// JAKA机器人
		/// </summary>
		m_jaka = techlego::robot_type::m_jaka,
		/// <summary>
		/// 库卡机器人
		/// </summary>
		m_kuka = techlego::robot_type::m_kuka
	};

	public ref struct shared_binary_protocol
	{
		std::shared_ptr<techlego::h_binary_protocol>* m_p = new std::shared_ptr<techlego::h_binary_protocol>;
	
		~shared_binary_protocol()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_binary_protocol()
		{
			delete m_p; m_p = nullptr;
		}
	};
	//add
	public ref struct unique_point_info
	{
		techlego::h_point_info* m_p = nullptr;
		~unique_point_info()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_point_info()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_point_info get_h_point_info();
	};
	//add
	public ref struct shared_point_info
	{
		std::shared_ptr<techlego::h_point_info>* m_p = new std::shared_ptr<techlego::h_point_info>;

		~shared_point_info()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_point_info()
		{
			delete m_p; m_p = nullptr;
		}

		h_point_info get_h_point_info();
	};
	//add
	public ref struct unique_remove_overlap
	{
		techlego::h_remove_overlap* m_p = nullptr;
		~unique_remove_overlap()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_remove_overlap()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_remove_overlap get_h_remove_overlap();
	};
	//add
	public ref struct shared_remove_overlap
	{
		std::shared_ptr<techlego::h_remove_overlap>* m_p = new std::shared_ptr<techlego::h_remove_overlap>;

		~shared_remove_overlap()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_remove_overlap()
		{
			delete m_p; m_p = nullptr;
		}

		h_remove_overlap get_h_remove_overlap();
	};
	//add
	public ref struct unique_mesh
	{
		techlego::h_mesh* m_p = nullptr;
		~unique_mesh()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_mesh()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_mesh get_h_mesh();
	};
	//add
	public ref struct shared_mesh
	{
		std::shared_ptr<techlego::h_mesh>* m_p = new std::shared_ptr<techlego::h_mesh>;

		~shared_mesh()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_mesh()
		{
			delete m_p; m_p = nullptr;
		}

		h_mesh get_h_mesh();
	};
	//add
	public ref struct unique_feature_align_correct_parameters
	{
		techlego::h_feature_align_correct_parameters* m_p = nullptr;
		~unique_feature_align_correct_parameters()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_feature_align_correct_parameters()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_feature_align_correct_parameters  get_h_feature_align_correct_parameters();
	};
	//add
	public ref struct shared_feature_align_correct_parameters
	{
		std::shared_ptr<techlego::h_feature_align_correct_parameters>* m_p = new std::shared_ptr<techlego::h_feature_align_correct_parameters>;

		~shared_feature_align_correct_parameters()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_feature_align_correct_parameters()
		{
			delete m_p; m_p = nullptr;
		}

		h_feature_align_correct_parameters get_h_feature_align_correct_parameters();
	};
	//add
	public ref struct unique_mark_info
	{
		techlego::h_mark_info* m_p = nullptr;
		~unique_mark_info()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_mark_info()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}
		h_mark_info get_h_mark_info();
	};
	//add
	public ref struct shared_mark_info
	{
		std::shared_ptr<techlego::h_mark_info>* m_p = new std::shared_ptr<techlego::h_mark_info>;

		~shared_mark_info()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_mark_info()
		{
			delete m_p; m_p = nullptr;
		}
		h_mark_info get_h_mark_info();
	};
	//add
	public ref struct unique_collect_parameters
	{
		techlego::h_collect_parameters* m_p = nullptr;
		~unique_collect_parameters()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_collect_parameters()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}
		h_collect_parameters get_h_collect_parameters();
	};
	//add
	public ref struct shared_collect_parameters
	{
		std::shared_ptr<techlego::h_collect_parameters>* m_p = new std::shared_ptr<techlego::h_collect_parameters>;

		~shared_collect_parameters()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_collect_parameters()
		{
			delete m_p; m_p = nullptr;
		}
		h_collect_parameters get_h_collect_parameters();
	};
	//add
	public ref struct unique_buffer
	{
		techlego::h_buffer* m_p = nullptr;
		~unique_buffer()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_buffer()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}
		h_buffer get_h_buffer();
	};
	//add
	public ref struct shared_buffer
	{
		std::shared_ptr<techlego::h_buffer>* m_p = new std::shared_ptr<techlego::h_buffer>;

		~shared_buffer()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_buffer()
		{
			delete m_p; m_p = nullptr;
		}
		h_buffer get_h_buffer();
	};
	//add
	public ref struct unique_sensitivity_param
	{
		techlego::h_sensitivity_param* m_p = nullptr;
		~unique_sensitivity_param()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_sensitivity_param()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}
		h_sensitivity_param get_h_sensitivity_param();
	};
	//add
	public ref struct shared_sensitivity_param
	{
		std::shared_ptr<techlego::h_sensitivity_param>* m_p = new std::shared_ptr<techlego::h_sensitivity_param>;

		~shared_sensitivity_param()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_sensitivity_param()
		{
			delete m_p; m_p = nullptr;
		}
		h_sensitivity_param get_h_sensitivity_param();
	};

	public ref struct unique_coordinate
	{
		techlego::h_coordinate* m_p = nullptr;

		~unique_coordinate()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_coordinate()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_coordinate get_h_coordinate();
	};


	public value struct shared_coordinate_view
	{
		std::shared_ptr<techlego::h_coordinate>* m_p;
		h_coordinate get_h_coordinate();
	};


	public ref struct shared_coordinate
	{
		std::shared_ptr<techlego::h_coordinate>* m_p = new std::shared_ptr<techlego::h_coordinate>;

		~shared_coordinate()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_coordinate()
		{
			delete m_p; m_p = nullptr;
		}

		h_coordinate get_h_coordinate();

		shared_coordinate_view get_view()
		{
			return { m_p };
		}
	};

	public ref struct unique_pt_cloud
	{
		techlego::h_pt_cloud* m_p = nullptr;

		~unique_pt_cloud()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_pt_cloud()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}
		h_pt_cloud get_h_pt_cloud();
	};

	public ref struct shared_pt_cloud
	{
		std::shared_ptr<techlego::h_pt_cloud>* m_p = new std::shared_ptr<techlego::h_pt_cloud>;

		~shared_pt_cloud()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_pt_cloud()
		{
			delete m_p; m_p = nullptr;
		}
		h_pt_cloud get_h_pt_cloud();
	};

	public value struct shared_base_object_view
	{
		std::shared_ptr<techlego::h_base_object>* m_p;
	};

	public ref struct shared_base_object
	{
		std::shared_ptr<techlego::h_base_object>* m_p = new std::shared_ptr<techlego::h_base_object>;
		~shared_base_object()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_base_object()
		{
			delete m_p; m_p = nullptr;
		}
		h_base_object get_h_base_object();
		shared_base_object_view GetView()
		{
			return { m_p };
		}
	};

	public ref struct unique_binding_objects
	{
		techlego::h_binding_objects* m_p = nullptr;

		~unique_binding_objects()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_binding_objects()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}
		h_binding_objects get_h_binding_objects();
	};

	public ref struct shared_binding_objects
	{
		std::shared_ptr<techlego::h_binding_objects>* m_p = new std::shared_ptr<techlego::h_binding_objects>;

		~shared_binding_objects()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_binding_objects()
		{
			delete m_p; m_p = nullptr;
		}
		h_binding_objects get_h_binding_objects();

	};

	public ref struct unique_image_info
	{
		techlego::h_image_info* m_p = nullptr;

		~unique_image_info()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_image_info()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_image_info get_h_image_info();
	};

	public ref struct shared_image_info
	{
		std::shared_ptr<techlego::h_image_info>* m_p = new std::shared_ptr<techlego::h_image_info>;

		~shared_image_info()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_image_info()
		{
			delete m_p; m_p = nullptr;
		}

		h_image_info get_h_image_info();
	};

	public ref struct unique_scan3d_client
	{
		techlego::h_scan3d_client* m_p = nullptr;

		~unique_scan3d_client()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_scan3d_client()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_scan3d_client get_h_scan3d_client();
	};

	public ref struct shared_scan3d_client
	{
		std::shared_ptr<techlego::h_scan3d_client>* m_p = new std::shared_ptr<techlego::h_scan3d_client>;

		~shared_scan3d_client()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_scan3d_client()
		{
			delete m_p; m_p = nullptr;
		}

		h_scan3d_client get_h_scan3d_client();
	};

	public ref struct unique_tree_3f
	{
		techlego::h_tree_3f* m_p = nullptr;

		~unique_tree_3f()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		!unique_tree_3f()
		{
			m_p->ReleaseSingle(); m_p = nullptr;
		}

		h_tree_3f get_h_tree_3f();
	};

	public ref struct shared_tree_3f
	{
		std::shared_ptr<techlego::h_tree_3f>* m_p = new std::shared_ptr<techlego::h_tree_3f>;

		~shared_tree_3f()
		{
			delete m_p; m_p = nullptr;
		}

		!shared_tree_3f()
		{
			delete m_p; m_p = nullptr;
		}

		h_tree_3f get_h_tree_3f();
	};


	public value struct pos3f
	{
		/// <summary>
		/// 代表坐标位置
		/// </summary>
		float m_x, m_y, m_z;
	};

	public value struct pos6f
	{
		float m_x, m_y, m_z;
		float m_nx, m_ny, m_nz;
	};

	public value struct rotate_3d_view
	{
		techlego::rotate_3d* m_p;

		void set_mr(array<double,2>^ m_r)
		{
			if (m_r->GetLength(0) < 3 || m_r->GetLength(1) < 3)
				throw;
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					m_p->m_r[i][j] = m_r[i, j];
				}
			}
		}

		array<double, 2>^ get_mr()
		{
			array<double, 2>^ ret = gcnew array<double, 2>(3,3);
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					ret[i,j] = m_p->m_r[i][j];
				}
			}
			return ret;
		}

		/// <summary>
		/// 得到两个旋转姿态之间的绝对旋转角度
		/// </summary>
		/// <param name="r3d">另外一个旋转姿态</param>
		/// <returns>角度,单位是°,始终大于等于0</returns>
		double get_angle_between_rotate_3d(rotate_3d_view^ r3d)
		{
			return m_p->get_angle_between_rotate_3d(*r3d->m_p);;
		}

		/// <summary>
		/// 旋转矩阵到欧拉角
		/// </summary>
		/// <param name="rpy">输出欧拉角,顺序是先转x再转y再转z</param>
		void to_rpy(array<double>^ rpy)
		{
			if (rpy->Length < 3)
				throw;
			pin_ptr<double> v = &rpy[0];
			double* p = v;
			size_t len = rpy->Length;
			m_p->to_rpy({ p,sizeof(double),len });
		}

		/// <summary>
		/// 欧拉角到旋转矩阵
		/// </summary>
		/// <param name="rpy">输入欧拉角,顺序是先转x再转y再转z</param>
		void from_rpy(array<double>^ rpy)
		{
			if (rpy->Length < 3)
				throw;
			pin_ptr<double> v = &rpy[0];
			double* p = v;
			size_t len = rpy->Length;
			m_p->from_rpy({ p,sizeof(double),len });

		}
		/// <summary>
		/// 旋转矩阵转换到四元数
		/// </summary>
		/// <param name="q">输出四元数</param>
		void to_quaternion(array<double>^ q)
		{
			if (q->Length < 4)
				throw;
			pin_ptr<double> v = &q[0];
			double* p = v;
			size_t len = q->Length;
			m_p->to_quaternion({ p,sizeof(double),len });

		}

		/// <summary>
		/// 四元数转换到旋转矩阵
		/// </summary>
		/// <param name="q">输入四元数</param>
		void from_quaternion(array<double>^ q)
		{
			if (q->Length < 4)
				throw;
			pin_ptr<double> v = &q[0];
			double* p = v;
			size_t len = q->Length;
			m_p->from_quaternion({ p,sizeof(double),len });

		}

		/// <summary>
		/// 旋转矩阵转换到旋转向量
		/// </summary>
		/// <param name="v">输出旋转向量</param>
		void to_vector(array<double>^ v)
		{
			if (v->Length < 3)
				throw;
			pin_ptr<double> pin = &v[0];
			double* p = pin;
			size_t len = v->Length;
			m_p->to_vector({ p,sizeof(double),len });

		}

		/// <summary>
		/// 旋转向量换到旋转矩阵
		/// </summary>
		/// <param name="v">输入旋转向量</param>
		void from_vector(array<double>^ v)
		{
			if (v->Length < 3)
				throw;
			pin_ptr<double> pin = &v[0];
			double* p = pin;
			size_t len = v->Length;
			m_p->from_vector({ p,sizeof(double),len });

		}

	};

	public ref struct rotate_3d
	{
		techlego::rotate_3d* m_p = new techlego::rotate_3d();
		~rotate_3d()
		{
			delete m_p; m_p = nullptr;
		}
		!rotate_3d()
		{
			delete m_p; m_p = nullptr;
		}
		rotate_3d_view get_view()
		{
			return { m_p };
		}

	};

	public value struct pose_3d_view
	{
		techlego::pose_3d* m_p;

		/// <summary>
		/// 获取平移向量和先行后列的旋转矩阵
		/// </summary>
		/// <param name="m_t">平移向量</param>
		/// <param name="m_r">旋转矩阵</param>
		void get_mt_mr(array<double>^ m_t, array<double, 2>^ m_r)
		{
			if (m_t->Length < 3 || m_r->GetLength(0) < 3 || m_r->GetLength(1) < 3)
				throw;
			for (int i = 0; i < 3; i++)
			{
				m_t[i] = m_p->m_t[i];
			}
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					m_r[i,j] = m_p->m_r[i][j];
				}
			}
		}

		/// <summary>
		/// 设置平移向量和先行后列的旋转矩阵
		/// </summary>
		/// <param name="m_t">平移向量</param>
		/// <param name="m_r">旋转矩阵</param>
		void set_mt_mr(array<double>^ m_t, array<double, 2>^ m_r)
		{
			if (m_t->Length < 3 || m_r->GetLength(0) < 3 || m_r->GetLength(1) < 3)
				throw;
			for (int i = 0; i < 3; i++)
			{
				m_p->m_t[i] = m_t[i];
			}
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					 m_p->m_r[i][j] = m_r[i, j];
				}
			}

		}

		void copyto(pose_3d_view a)
		{
			*a.m_p = *m_p;
		}

		/// <summary>
		/// 得到两个旋转姿态之间的绝对旋转角度
		/// </summary>
		/// <param name="r3d">另外一个旋转姿态</param>
		/// <returns>角度,单位是°,始终大于等于0</returns>
		double get_angle_between_rotate_3d(rotate_3d_view^ r3d)
		{
			return m_p->get_angle_between_rotate_3d(*r3d->m_p);;
		}

		/// <summary>
		/// 旋转矩阵到欧拉角
		/// </summary>
		/// <param name="rpy">输出欧拉角,顺序是先转x再转y再转z</param>
		void to_rpy(array<double>^ rpy)
		{
			if (rpy->Length < 3)
				throw;
			pin_ptr<double> v = &rpy[0];
			double* p = v;
			size_t len = rpy->Length;
			m_p->to_rpy({ p,sizeof(double),len });
		}

		/// <summary>
		/// 欧拉角到旋转矩阵
		/// </summary>
		/// <param name="rpy">输入欧拉角,顺序是先转x再转y再转z</param>
		void from_rpy(array<double>^ rpy)
		{
			if (rpy->Length < 3)
				throw;
			pin_ptr<double> v = &rpy[0];
			double* p = v;
			size_t len = rpy->Length;
			m_p->from_rpy({ p,sizeof(double),len });

		}
		/// <summary>
		/// 旋转矩阵转换到四元数
		/// </summary>
		/// <param name="q">输出四元数</param>
		void to_quaternion(array<double>^ q)
		{
			if (q->Length < 4)
				throw;
			pin_ptr<double> v = &q[0];
			double* p = v;
			size_t len = q->Length;
			m_p->to_quaternion({ p,sizeof(double),len });

		}

		/// <summary>
		/// 四元数转换到旋转矩阵
		/// </summary>
		/// <param name="q">输入四元数</param>
		void from_quaternion(array<double>^ q)
		{
			if (q->Length < 4)
				throw;
			pin_ptr<double> v = &q[0];
			double* p = v;
			size_t len = q->Length;
			m_p->from_quaternion({ p,sizeof(double),len });

		}

		/// <summary>
		/// 旋转矩阵转换到旋转向量
		/// </summary>
		/// <param name="v">输出旋转向量</param>
		void to_vector(array<double>^ v)
		{
			if (v->Length < 3)
				throw;
			pin_ptr<double> pin = &v[0];
			double* p = pin;
			size_t len = v->Length;
			m_p->to_vector({ p,sizeof(double),len });

		}

		/// <summary>
		/// 旋转向量换到旋转矩阵
		/// </summary>
		/// <param name="v">输入旋转向量</param>
		void from_vector(array<double>^ v)
		{
			if (v->Length < 3)
				throw;
			pin_ptr<double> pin = &v[0];
			double* p = pin;
			size_t len = v->Length;
			m_p->from_vector({ p,sizeof(double),len });

		}


	};

	public ref struct pose_3d
	{
		techlego::pose_3d* m_p = new techlego::pose_3d();
		~pose_3d()
		{
			delete m_p; m_p = nullptr;
		}
		!pose_3d()
		{
			delete m_p; m_p = nullptr;
		}
		pose_3d_view get_view()
		{
			return { m_p };
		}
	};

	public value struct pos3d_view
	{
		techlego::pos3d* m_p;
		/// <summary>
		/// 代表坐标位置
		/// </summary>
		double m_x, m_y, m_z;

		void set_para()
		{
			m_p->m_x = m_x;
			m_p->m_y = m_y;
			m_p->m_z = m_z;
		}
		/// <summary>
		/// 设置参数
		/// </summary>
		/// <param name="m">代表坐标位置</param>
		void set_para(array<double>^ m)
		{
			if (m->Length < 3)
				throw;
			m_p->m_x = m[0];
			m_p->m_y = m[1];
			m_p->m_z = m[2];
		}

		double get_x() { return m_p->m_x; }
		double get_y() { return m_p->m_y; }
		double get_z() { return m_p->m_z; }

		void set_x(double v) { m_p->m_x = v; }
		void set_y(double v) { m_p->m_y = v; }
		void set_z(double v) { m_p->m_z = v; }

	};

	public ref struct pos3d
	{
		techlego::pos3d* m_p = new techlego::pos3d();
		~pos3d()
		{
			delete m_p; m_p = nullptr;
		}
		!pos3d()
		{
			delete m_p; m_p = nullptr;
		}
		pos3d_view get_view()
		{
			return { m_p };
		}

	};

	public value struct pos6d_view
	{
		techlego::pos6d* m_p;
	};

	public ref struct pos6d
	{
		techlego::pos6d* m_p = new techlego::pos6d();
		~pos6d()
		{
			delete m_p; m_p = nullptr;
		}
		!pos6d()
		{
			delete m_p; m_p = nullptr;
		}
		pos6d_view get_view()
		{
			return { m_p };
		}

	};

	public value struct pose_3d_with_pt_view
	{
		techlego::pose_3d_with_pt* m_p;

		/// <summary>
		/// 与位姿固连的点z
		/// </summary>
		/// <returns>数据z</returns>
		double get_pos3d_z()
		{
			return m_p->m_pt.m_z;
		}

		/// <summary>
		/// 位姿
		/// </summary>
		/// <returns>位姿</returns>
		pose_3d^ get_pose_3d()
		{
			pose_3d^ r = gcnew pose_3d;
			*r->m_p = m_p->m_pose;
			return r;
		}
	};

	public ref struct pose_3d_with_pt
	{
		techlego::pose_3d_with_pt* m_p = new techlego::pose_3d_with_pt();
		~pose_3d_with_pt()
		{
			delete m_p; m_p = nullptr;
		}
		!pose_3d_with_pt()
		{
			delete m_p; m_p = nullptr;
		}
		pose_3d_with_pt_view get_view()
		{
			return { m_p };
		}
	};

	public value struct valid_pos_normal_view
	{
		techlego::valid_pos_normal* m_p;

		/// <summary>
		/// 设置参数
		/// </summary>
		/// <param name="m_pos_valid">m_x,m_y,m_z是否有效</param>
		/// <param name="m_x">3D坐标x</param>
		/// <param name="m_y">3D坐标y</param>
		/// <param name="m_z">3D坐标z</param>
		void set_para(bool m_pos_valid, float m_x, float m_y, float m_z)
		{
			m_p->m_pos_valid = m_pos_valid;
			m_p->m_x = m_x;
			m_p->m_y = m_y;
			m_p->m_z = m_z;
		}

		/// <summary>
		/// 获取参数值
		/// </summary>
		/// <param name="m_pos_valid">m_x,m_y,m_z是否有效</param>
		/// <param name="m_normal_valid">m_nx,m_ny,m_nz是否有效</param>
		/// <param name="pos">3D坐标和点的单位法向量六位</param>
		void get_para(bool% m_pos_valid, bool% m_normal_valid, array<float>^ pos)
		{
			if (pos->Length < 6)
				throw;
			m_pos_valid = m_p->m_pos_valid;
			m_normal_valid = m_p->m_normal_valid;
			pos[0] = m_p->m_x;
			pos[1] = m_p->m_y;
			pos[2] = m_p->m_z;
			pos[3] = m_p->m_nx;
			pos[4] = m_p->m_ny;
			pos[5] = m_p->m_nz;
		}

	};

	public ref struct valid_pos_normal
	{
		techlego::valid_pos_normal* m_p = new techlego::valid_pos_normal();
		~valid_pos_normal()
		{
			delete m_p; m_p = nullptr;
		}
		!valid_pos_normal()
		{
			delete m_p; m_p = nullptr;
		}
		valid_pos_normal_view get_view()
		{
			return { m_p };
		}
	};

	public value struct hand_eye_data_view
	{
		techlego::hand_eye_data* m_p;
	};

	public ref struct hand_eye_data
	{
		techlego::hand_eye_data* m_p = new techlego::hand_eye_data();
		~hand_eye_data()
		{
			delete m_p; m_p = nullptr;
		}
		!hand_eye_data()
		{
			delete m_p; m_p = nullptr;
		}
		hand_eye_data_view get_view()
		{
			return { m_p };
		}
	};

	public value struct camera_para2_view
	{
		techlego::camera_para2* m_p;

		/// <summary>
		/// 获取kc径向畸变1,径向畸变2,切向畸变1,切向畸变2,径向畸变3、fc焦距、cc光学中心数据
		/// </summary>
		/// <param name="m_kc">输入输出kc</param>
		/// <param name="m_fc">输入输出fc</param>
		/// <param name="m_cc">输入输出cc</param>
		void get_kc_fc_cc(array<double>^ m_kc, array<double>^ m_fc, array<double>^ m_cc)
		{
			// 检查输入数组的大小，防止越界
			if (m_kc->Length < 5 || m_fc->Length < 2 || m_cc->Length < 2)
				throw;
			
			for (int i = 0; i < 5; i++)
			{
				m_kc[i] = m_p->m_kc[i];
			}
			for (int i = 0; i < 2; i++)
			{
				m_fc[i] = m_p->m_fc[i];
				m_cc[i] = m_p->m_cc[i];
			}
		}
	};

	public ref struct camera_para2
	{
		techlego::camera_para2* m_p = new techlego::camera_para2();
		~camera_para2()
		{
			delete m_p; m_p = nullptr;
		}
		!camera_para2()
		{
			delete m_p; m_p = nullptr;
		}
		camera_para2_view get_view()
		{
			return { m_p };
		}
	};

	public value struct hand_eye_input_view
	{
		techlego::hand_eye_input* m_p;

		/// <summary>
		/// 设置参数
		/// </summary>
		/// <param name="m_scan_pt">扫描标志点位置</param>
		/// <param name="m_hand">机械手末端位置</param>
		/// <param name="m_q">机械手末端四元数</param>
		void set_para(pos3d^ m_scan_pt, pos3d^ m_hand, array<double>^ m_q)
		{
			if (m_q->Length < 4)
				throw;
			auto scan_view = m_scan_pt->get_view();
			auto hand_view = m_hand->get_view();

			m_p->m_scan_pt.m_x = scan_view.get_x();
			m_p->m_scan_pt.m_y = scan_view.get_y();
			m_p->m_scan_pt.m_z = scan_view.get_z();

			m_p->m_hand.m_x = hand_view.get_x();
			m_p->m_hand.m_y = hand_view.get_y();
			m_p->m_hand.m_z = hand_view.get_z();

			m_p->m_q0 = m_q[0];
			m_p->m_q1 = m_q[1];
			m_p->m_q2 = m_q[2];
			m_p->m_q3 = m_q[3];
		}
	};

	public ref struct hand_eye_input
	{
		techlego::hand_eye_input* m_p = new techlego::hand_eye_input();
		~hand_eye_input()
		{
			delete m_p; m_p = nullptr;
		}
		!hand_eye_input()
		{
			delete m_p; m_p = nullptr;
		}
		hand_eye_input_view get_view()
		{
			return { m_p };
		}

		virtual System::String^ ToString() override
		{
			return System::String::Format(
				"ScanPt: ({0:F3}, {1:F3}, {2:F3}), Hand: ({3:F3}, {4:F3}, {5:F3}), Q: ({6:F3}, {7:F3}, {8:F3}, {9:F3})",
				m_p->m_scan_pt.m_x, m_p->m_scan_pt.m_y, m_p->m_scan_pt.m_z,
				m_p->m_hand.m_x, m_p->m_hand.m_y, m_p->m_hand.m_z,
				m_p->m_q0, m_p->m_q1, m_p->m_q2, m_p->m_q3
			);
		}

	};

	TECHLEGO_BIN_VECTOR_VIEW(pose_3d_view, techlego::pose_3d, vector_pose_3d_view)
	TECHLEGO_BIN_VECTOR(pose_3d_view, techlego::pose_3d, vector_pose_3d)
	TECHLEGO_BIN_VECTOR_NO_POINTER(unsigned char, unsigned char, vector_unsigned_char)
	//add
	TECHLEGO_BIN_VECTOR_NO_POINTER(double, double, vector_double)
	TECHLEGO_BIN_VECTOR_NO_POINTER(float, float, vector_float)
	TECHLEGO_BIN_VECTOR_NO_POINTER(int, int, vector_int)
	TECHLEGO_BIN_VECTOR_NO_POINTER(unsigned int, unsigned int, vector_unsigned_int)
	TECHLEGO_BIN_VECTOR_NO_POINTER(size_t, size_t, vector_size_t)
	TECHLEGO_BIN_VECTOR_NO_POINTER(char, char, vector_char)
	TECHLEGO_BIN_VECTOR_VIEW(shared_coordinate_view, std::shared_ptr<techlego::h_coordinate>, vector_shared_coordinate_view)
	TECHLEGO_BIN_VECTOR_VIEW(shared_base_object_view, std::shared_ptr<techlego::h_base_object>, vector_shared_base_object_view)
	TECHLEGO_BIN_VECTOR(shared_coordinate_view, std::shared_ptr<techlego::h_coordinate>, vector_shared_coordinate)
	TECHLEGO_BIN_VECTOR(shared_base_object_view, std::shared_ptr<techlego::h_base_object>, vector_shared_base_object)


	//wang_add
	public value struct h_point_info
	{
		techlego::h_point_info* m_p;
		
		static unique_point_info^ make_unique()
		{
			auto ret = techlego::h_point_info::make_unique();
			auto ui = gcnew unique_point_info;
			ui->m_p = ret.release();
			return ui;
		};

		static shared_point_info^ make_shared()
		{
			auto ui = gcnew shared_point_info;
			*ui->m_p = techlego::h_point_info::make_shared();
			return ui;
		}

		void get_point_info(vector_double^ pt)
		{
			m_p->get_point_info(*pt->m_native_vector);
		}
	};
	//add
	public ref struct vector_h_point_info
	{
		bin::vector_h<techlego::h_point_info>* m_p = new bin::vector_h<techlego::h_point_info>;

		~vector_h_point_info()
		{
			delete m_p; m_p = nullptr;
		}

		!vector_h_point_info()
		{
			delete m_p; m_p = nullptr;
		}

		h_point_info get_by_index(size_t index)
		{
			return { &(*m_p)[index] };
		}

		size_t get_size()
		{
			return { (*m_p).m_size };
		}
	};
	//add
	public value struct h_mark_info
	{
		techlego::h_mark_info* m_p;

		static unique_mark_info^ make_unique()
		{
			auto ret = techlego::h_mark_info::make_unique();
			auto ui = gcnew unique_mark_info;
			ui->m_p = ret.release();
			return ui;
		};

		static shared_mark_info^ make_shared()
		{
			auto ui = gcnew shared_mark_info;
			*ui->m_p = techlego::h_mark_info::make_shared();
			return ui;
		}

		/// <summary>
		/// 获取单个标记点信息接口
		/// </summary>
		/// <param name="mk">返回的标记点位信息 包含x y z nx ny nz 与半径r</param>
		void get_mark_info(vector_double^ mk)
		{
			m_p->get_mark_info(*mk->m_native_vector);
		}

	};
	//add
	public ref struct vector_h_mark_info
	{
		bin::vector_h<techlego::h_mark_info>* m_p = new bin::vector_h<techlego::h_mark_info>;

		~vector_h_mark_info()
		{
			delete m_p; m_p = nullptr;
		}

		!vector_h_mark_info()
		{
			delete m_p; m_p = nullptr;
		}

		h_mark_info get_by_index(size_t index)
		{
			return { &(*m_p)[index] };
		}

		size_t get_size()
		{
			return { (*m_p).m_size };
		}
	};
	//add
	public value struct h_remove_overlap
	{
		techlego::h_remove_overlap* m_p;

		static unique_remove_overlap^ make_unique()
		{
			auto ret = techlego::h_remove_overlap::make_unique();
			auto ui = gcnew unique_remove_overlap;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_remove_overlap^ make_shared()
		{
			auto ui = gcnew shared_remove_overlap;
			*ui->m_p = techlego::h_remove_overlap::make_shared();
			return ui;
		}

		void set_enable(bool val, bool enable)
		{
			m_p->set_enable(val, enable);
		}
		void set_enable(bool val)
		{
			bool enable = true;
			set_enable(val, enable);
		}

		void set_factor(double val, bool enable)
		{
			m_p->set_factor(val, enable);
		}
		void set_factor(double val)
		{
			bool enable = true;
			set_factor(val, enable);
		}

		void set_deep(double val, bool enable)
		{
			m_p->set_deep(val, enable);
		}
		void set_deep(double val)
		{
			bool enable = true;
			set_deep(val, enable);
		}

	};

	//add
	public value struct h_mesh
	{
		techlego::h_mesh* m_p;

		static unique_mesh^ make_unique()
		{
			auto ret = techlego::h_mesh::make_unique();
			auto ui = gcnew unique_mesh;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_mesh^ make_shared()
		{
			auto ui = gcnew shared_mesh;
			*ui->m_p = techlego::h_mesh::make_shared();
			return ui;
		}
		/// <summary>
		/// 得到顶点数组
		/// </summary>
		/// <returns>顶点数组</returns>
		array<pos3f>^ get_vertices()
		{
			bin::h_span<techlego::pos3f> temp = m_p->get_vertices();
			array<pos3f>^ ret = gcnew array<pos3f>(temp.m_count);
			for (size_t i = 0; i < temp.m_count; i++)
			{
				ret[i].m_x = temp[i].m_x;
				ret[i].m_y = temp[i].m_y;
				ret[i].m_z = temp[i].m_z;
			}
			return ret;
		}
		/// <summary>
		/// 得到三角形索引数组
		/// </summary>
		/// <returns>三角形索引数组,代表3个顶点的序号</returns>
		array<array<unsigned int>^>^ get_triangles()
		{
			bin::h_span<std::array<unsigned, 3>>tem = m_p->get_triangles();
			array<array<unsigned int>^>^ ret = gcnew array<array<unsigned int>^>(tem.m_count);
			for (int i = 0; i < tem.m_count; i++) {
				ret[i] = gcnew array<unsigned int>(3);
			}
			for (size_t i = 0; i < tem.m_count; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					ret[i][j] = tem[i][j];
				}
			}
			return ret;
		}

	};
	//add
	public value struct h_feature_align_correct_parameters
	{
		techlego::h_feature_align_correct_parameters* m_p;

		static unique_feature_align_correct_parameters^ make_unique()
		{
			auto ret = techlego::h_feature_align_correct_parameters::make_unique();
			auto ui = gcnew unique_feature_align_correct_parameters;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_feature_align_correct_parameters^ make_shared()
		{
			auto ui = gcnew shared_feature_align_correct_parameters;
			*ui->m_p = techlego::h_feature_align_correct_parameters::make_shared();
			return ui;
		}

		/// <summary>
		/// 勾选特征拼接修正
		/// </summary>
		/// <param name="val">true代表选中</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_enable(bool val, bool enable)
		{
			m_p->set_enable(val, enable);
		}

		void set_enable(bool val)
		{
			set_enable(val, true);
		}

		/// <summary>
		/// 最小连接
		/// </summary>
		/// <param name="val">值</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_min_connection(double val, bool enable)
		{
			m_p->set_min_connection(val, enable);
		}

		void set_min_connection(double val)
		{
			set_min_connection(val, true);
		}

		/// <summary>
		/// 最大连接
		/// </summary>
		/// <param name="val">值</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_max_connection(double val, bool enable)
		{
			m_p->set_max_connection(val, enable);
		}

		void set_max_connection(double val)
		{
			set_max_connection(val, true);
		}

		/// <summary>
		/// 迭代次数
		/// </summary>
		/// <param name="val">值</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_iterations(int32_t val, bool enable)
		{
			m_p->set_iterations(val, enable);
		}

		void set_iterations(int32_t val)
		{
			set_iterations(val, true);
		}

		/// <summary>
		/// 采样移动数据
		/// </summary>
		/// <param name="val">值</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_sample_moving(bool val, bool enable)
		{
			m_p->set_sample_moving(val, enable);
		}

		void set_sample_moving(bool val)
		{
			set_sample_moving(val, true);
		}

		/// <summary>
		/// 采样数
		/// </summary>
		/// <param name="val">值</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_sample_count(int32_t val, bool enable)
		{
			m_p->set_sample_count(val, enable);
		}

		void set_sample_count(int32_t val)
		{
			set_sample_count(val, true);
		}

		/// <summary>
		/// 投影距离
		/// </summary>
		/// <param name="val">值</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_project_dist(bool val, bool enable)
		{
			m_p->set_project_dist(val, enable);
		}

		void set_project_dist(bool val)
		{
			set_project_dist(val, true);
		}

	};
	//add
	public value struct h_collect_parameters
	{
		techlego::h_collect_parameters* m_p;

		static unique_collect_parameters^ make_unique()
		{
			auto ret = techlego::h_collect_parameters::make_unique();
			auto ui = gcnew unique_collect_parameters;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_collect_parameters^ make_shared()
		{
			auto ui = gcnew shared_collect_parameters;
			*ui->m_p = techlego::h_collect_parameters::make_shared();
			return ui;
		}
		/// <summary>
		/// 横向采集范围设置
		/// </summary>
		/// <param name="val">采集范围,最大是1</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_h_scan_range(double val, bool enable)
		{
			m_p->set_h_scan_range(val, enable);
		}

		void set_h_scan_range(double val)
		{
			set_h_scan_range(val, true);
		}

		/// <summary>
		/// 纵向采集范围设置
		/// </summary>
		/// <param name="val">采集范围,最大是1</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_v_scan_range(double val, bool enable)
		{
			m_p->set_v_scan_range(val, enable);
		}

		void set_v_scan_range(double val)
		{
			set_v_scan_range(val, true);
		}

		/// <summary>
		/// 设置标记点识别灵敏度
		/// </summary>
		/// <param name="val">灵敏度,数值越小越灵敏</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_recognition_sense(int8_t val, bool enable)
		{
			m_p->set_recognition_sense(val, enable);
		}

		void set_recognition_sense(int8_t val)
		{
			set_recognition_sense(val, true);
		}

		/// <summary>
		/// 设置标记点识别均匀度
		/// </summary>
		/// <param name="val">均匀度,数值越小越要求圆圈内颜色均匀性越好</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_recognition_uniformity(int8_t val, bool enable)
		{
			m_p->set_recognition_uniformity(val, enable);
		}

		void set_recognition_uniformity(int8_t val)
		{
			set_recognition_uniformity(val, true);
		}

		/// <summary>
		/// 设置灰度噪声
		/// </summary>
		/// <param name="val">越大会过滤掉更多噪声,但采集灵敏度会下降</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_gray_noise(int8_t val, bool enable)
		{
			m_p->set_gray_noise(val, enable);
		}

		void set_gray_noise(int8_t val)
		{
			set_gray_noise(val, true);
		}

		/// <summary>
		/// 设置坏点去除
		/// </summary>
		/// <param name="val">越大去除能力越强</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_bad_points_removal(int8_t val, bool enable)
		{
			m_p->set_bad_points_removal(val, enable);
		}

		void set_bad_points_removal(int8_t val)
		{
			set_bad_points_removal(val, true);
		}

		/// <summary>
		/// 是否允许过曝
		/// </summary>
		/// <param name="val">true代表允许,高亮的部位也会扫描到,但精度降低</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_allow_over_exposure(bool val, bool enable)
		{
			m_p->set_allow_over_exposure(val, enable);
		}

		void set_allow_over_exposure(bool val)
		{
			set_allow_over_exposure(val, true);
		}

		/// <summary>
		/// 扫描过程中增亮
		/// </summary>
		/// <param name="val">true代表增亮</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_super_bright_scanning(bool val, bool enable)
		{
			m_p->set_super_bright_scanning(val, enable);
		}

		void set_super_bright_scanning(bool val)
		{
			set_super_bright_scanning(val, true);
		}

		/// <summary>
		/// 设置灰度范围最小值
		/// </summary>
		/// <param name="val">最小灰度,相当于最低采集到的亮度</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_gray_range_min(int16_t val, bool enable)
		{
			m_p->set_gray_range_min(val, enable);
		}

		void set_gray_range_min(int16_t val)
		{
			set_gray_range_min(val, true);
		}

		/// <summary>
		/// 设置灰度范围最大值
		/// </summary>
		/// <param name="val">最大灰度,相当于最高采集到的亮度</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_gray_range_max(int16_t val, bool enable)
		{
			m_p->set_gray_range_max(val, enable);
		}

		void set_gray_range_max(int16_t val)
		{
			set_gray_range_max(val, true);
		}

		/// <summary>
		/// 设置精度优先
		/// </summary>
		/// <param name="val">这个值越小,精度越高,但采集范围越小</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_accuracy_first(double val, bool enable)
		{
			m_p->set_accuracy_first(val, enable);
		}

		void set_accuracy_first(double val)
		{
			set_accuracy_first(val, true);
		}

		/// <summary>
		/// 无编码光栅
		/// </summary>
		/// <param name="val">true代表没有编码光栅硬件</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_no_raster(bool val, bool enable)
		{
			m_p->set_no_raster(val, enable);
		}

		void set_no_raster(bool val)
		{
			set_no_raster(val, true);
		}

		/// <summary>
		/// 设置分辨率级别
		/// </summary>
		/// <param name="val">越大,分辨率越低,但是采集上点能力越强</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_resolution_level(int8_t val, bool enable)
		{
			m_p->set_resolution_level(val, enable);
		}

		void set_resolution_level(int8_t val)
		{
			set_resolution_level(val, true);
		}

		/// <summary>
		/// 设置快速扫描
		/// </summary>
		/// <param name="val">true代表采用快速扫描模式,同时会增加采集噪声</param>
		/// <param name="enable">是否设置该参数,false代表维持原有的不变</param>
		void set_fast_scan(bool val, bool enable)
		{
			m_p->set_fast_scan(val, enable);
		}

		void set_fast_scan(bool val)
		{
			set_fast_scan(val, true);
		}

	};
	//add
	public value struct h_buffer
	{
		techlego::h_buffer* m_p;

		static unique_buffer^ make_unique()
		{
			auto ret = techlego::h_buffer::make_unique();
			auto ui = gcnew unique_buffer;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_buffer^ make_shared()
		{
			auto ui = gcnew shared_buffer;
			*ui->m_p = techlego::h_buffer::make_shared();
			return ui;
		}

		/// <summary>
		/// 宽字符串转换到utf8字符串
		/// </summary>
		/// <param name="w">宽字符串</param>
		/// <returns>utf8字符串</returns>
		System::String^ wchar_to_utf8(System::String^ w)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(w);
			char* str = m_p->wchar_to_utf8(wchar_path);
			return msclr::interop::marshal_as<System::String^>(str);
		}

		/// <summary>
		/// 得到指向数据的指针
		/// </summary>
		/// <returns>数据指针</returns>
		System::String^ get_data()
		{
			char* str = m_p->get_data();
			return msclr::interop::marshal_as<System::String^>(str);
		}
	};
	//add
	public value struct h_sensitivity_param
	{
		techlego::h_sensitivity_param* m_p;

		static unique_sensitivity_param^ make_unique()
		{
			auto ret = techlego::h_sensitivity_param::make_unique();
			auto ui = gcnew unique_sensitivity_param;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_sensitivity_param^ make_shared()
		{
			auto ui = gcnew shared_sensitivity_param;
			*ui->m_p = techlego::h_sensitivity_param::make_shared();
			return ui;
		}

		/// <summary>
		/// 得到"工具/设置/扫描参数/采集灵敏度"的引用
		/// </summary>
		/// <returns>引用</returns>
		signed char* sensitivity()
		{
			return &(m_p->sensitivity());
		}

		/// <summary>
		/// 得到"工具/设置/其它/最大允许角度"的引用
		/// </summary>
		/// <returns>引用</returns>
		signed char* max_angle()
		{
			return &(m_p->max_angle());

		}

		/// <summary>
		/// 得到"工具/设置/其它/去除虚点"的引用
		/// </summary>
		/// <returns>引用</returns>
		bool* remove_fake_points()
		{
			return &(m_p->remove_fake_points());

		}

		/// <summary>
		/// 得到相机窗口中对焦级别
		/// </summary>
		/// <returns>对焦级别浮点数字符串</returns>
		System::String^ get_focus_level()
		{
			const char* str = m_p->get_focus_level();
			System::String^ sstr = gcnew System::String(str);
			return sstr;
		}

		/// <summary>
		/// 设置相机窗口中对焦级别
		/// </summary>
		/// <param name="level">对焦级别浮点数字符串</param>
		void set_focus_level(System::String^ level)
		{
			pin_ptr<const wchar_t> str = PtrToStringChars(level);
			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer1(object_info(alloca(object_info)));
			char* utf8_str = buffer1->wchar_to_utf8(str);
			m_p->set_focus_level(utf8_str);

		}

		/// <summary>
		/// 得到"工具/设备常数/相机灵敏度"的引用
		/// </summary>
		/// <returns>引用</returns>
		signed char* camera_sensitivity()
		{
			return &(m_p->camera_sensitivity());

		}

		/// <summary>
		/// 得到"采集/参数/灰度范围"的引用
		/// </summary>
		/// <returns>灰度范围最小值的引用</returns>
		short* low_gray_value()
		{
			return &(m_p->low_gray_value());

		}

		/// <summary>
		/// 得到"采集/参数/灰度范围"的引用
		/// </summary>
		/// <returns>灰度范围最大值的引用</returns>
		short* high_gray_value()
		{
			return &(m_p->high_gray_value());

		}

		/// <summary>
		/// 得到"采集/参数/允许高亮"的引用
		/// </summary>
		/// <returns>引用</returns>
		bool* allow_overexposure()
		{
			return &(m_p->allow_overexposure());

		}

		/// <summary>
		/// 得到近景深
		/// </summary>
		/// <returns>近景深浮点数字符串,如果为0表示未设置</returns>
		System::String^ get_near_dof()
		{
			const char* str = m_p->get_near_dof();
			System::String^ sstr = gcnew System::String(str);
			return sstr;

		}

		/// <summary>
		/// 得到远景深
		/// </summary>
		/// <returns>远景深浮点数字符串,如果为0表示未设置</returns>
		System::String^ get_far_dof()
		{
			const char* str = m_p->get_far_dof();
			System::String^ sstr = gcnew System::String(str);
			return sstr;

		}

		/// <summary>
		/// 设置近景深
		/// </summary>
		/// <returns>近景深浮点数字符串</returns>
		void set_near_dof(System::String^ near_dof)
		{
			pin_ptr<const wchar_t> str = PtrToStringChars(near_dof);
			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer1(object_info(alloca(object_info)));
			char* utf8_str = buffer1->wchar_to_utf8(str);
			m_p->set_near_dof(utf8_str);

		}

		/// <summary>
		/// 设置远景深
		/// </summary>
		/// <param name="far_dof">远景深浮点数字符串</param>
		void set_far_dof(System::String^ far_dof)
		{
			pin_ptr<const wchar_t> str = PtrToStringChars(far_dof);
			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer1(object_info(alloca(object_info)));
			char* utf8_str = buffer1->wchar_to_utf8(str);
			m_p->set_far_dof(utf8_str);

		}

		/// <summary>
		/// 设置快速扫描
		/// </summary>
		/// <param name="fast_scan">true代表采用快速扫描模式,同时会增加采集噪声</param>
		void set_fast_scan(bool fast_scan)
		{
			m_p->set_fast_scan(fast_scan);
		}

		/// <summary>
		/// 得到快速扫描的设置
		/// </summary>
		/// <returns>当前快速扫描的设置,nullptr代表不支持该参数</returns>
		bool get_fast_scan()
		{
			auto ret = m_p->get_fast_scan();
			return *ret;
		}

	};

	public value struct h_image_info
	{
		techlego::h_image_info* m_p;

		unique_image_info^ make_unique()
		{
			auto ret = techlego::h_image_info::make_unique();
			auto ui = gcnew unique_image_info;
			ui->m_p = ret.release();
			return ui;
		}

		shared_image_info^ make_shared()
		{
			auto ui = gcnew shared_image_info;
			*ui->m_p = techlego::h_image_info::make_shared();
			return ui;
		}

		bool get_information(vector_unsigned_char^ img, [sri::Out]int% width, [sri::Out]int% height, [sri::Out]unsigned char% byte_count)
		{
			int width2, height2;
			unsigned char byte_count2;

			if (!m_p->get_information(*img->m_native_vector, width2, height2, byte_count2))
				return false;

			width = width2; height = height2; byte_count = byte_count2;
			return true;
		}

		bool draw(System::IntPtr dc, int x, int y, int width, int height)
		{
			return m_p->draw(HDC(dc.ToPointer()), x, y, width, height);
		}
	};

	public ref struct vector_h_image_info
	{
		bin::vector_h<techlego::h_image_info>* m_p = new bin::vector_h<techlego::h_image_info>;

		~vector_h_image_info()
		{
			delete m_p; m_p = nullptr;
		}

		!vector_h_image_info()
		{
			delete m_p; m_p = nullptr;
		}

		h_image_info get_by_index(size_t index)
		{
			return { &(*m_p)[index] };
		}

		size_t get_size()
		{
			return { (*m_p).m_size };
		}
	};

	TECHLEGO_BIN_VECTOR_NO_POINTER(pos6f, techlego::pos6f, vector_pos6f)
		//add
	TECHLEGO_BIN_VECTOR_NO_POINTER(pos3f, techlego::pos3f, vector_pos3f)

	public value struct h_scan3d_client
	{
		techlego::h_scan3d_client* m_p;

		static unique_scan3d_client^ make_unique(shared_binary_protocol^ protocol)
		{
			auto ret = techlego::h_scan3d_client::make_unique(*protocol->m_p);
			unique_scan3d_client^ uc = gcnew unique_scan3d_client();
			uc->m_p = ret.release();
			return uc;
		}

		static shared_scan3d_client^ make_shared(shared_binary_protocol^ protocol)
		{
			shared_scan3d_client^ sc = gcnew shared_scan3d_client();
			*sc->m_p = techlego::h_scan3d_client::make_shared(*protocol->m_p);
			return sc;
		}

		/// <summary>
		/// 开始扫描一次
		/// </summary>
		/// <returns>是否成功</returns>
		bool start_scan()
		{
			return m_p->start_scan();
		}

		/// <summary>
		/// 扫描一次并得到点云
		/// </summary>
		/// <param name="points">得到的点云数据</param>
		/// <returns>是否成功</returns>
		bool scan_and_get_data(vector_pos6f^ points)
		{
			return m_p->scan_and_get_data(*points->m_native_vector);
		}

		/// <summary>
		/// 得到相机图片数据
		/// </summary>
		/// <param name="image_info">图片数据</param>
		void get_camera_data(vector_h_image_info^ image_info)
		{
			m_p->get_camera_data(*image_info->m_p);
		}

		/// <summary>
		/// 得到单个相机图片数据
		/// </summary>
		/// <param name="image_info">图片数据</param>
		/// <param name="camera_index">相机序号,0代表左相机,1代表右相机</param>
		void get_single_camera_data(unique_image_info^ image_info, signed char camera_index)
		{
			m_p->get_single_camera_data(*image_info->m_p, camera_index);
		}

		//add
		
		/// <summary>
		/// 创建新工程
		/// </summary>
		/// <param name="path">工程路径</param>
		/// <param name="name">工程名称</param>
		/// <returns>是否成功</returns>
		bool create_project(System::String^ path, System::String^ name)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(path);
			pin_ptr<const wchar_t> wchar_name = PtrToStringChars(name);
			
			//auto buffer = techlego::h_buffer::make_unique();
			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer1(object_info(alloca(object_info)));
			bin::h_stack buffer2(object_info(alloca(object_info)));
			char* utf8_path = buffer1->wchar_to_utf8(wchar_path);
			char* utf8_name = buffer2->wchar_to_utf8(wchar_name);
			return m_p->create_project(utf8_path, utf8_name);
		}

		/// <summary>
		/// 组合采集,允许选择不同的扫描成分,也允许多次扫描合并到同一组
		/// </summary>
		/// <param name="merge_to_current">是否合并到当前组</param>
		/// <param name="scan_marks">是否采集标志点</param>
		/// <param name="scan_features">是否采集纹理特征</param>
		/// <param name="scan_points">是否采集点云</param>
		/// <returns>是否成功</returns>
		bool start_multi_scan(bool merge_to_current, signed char scan_marks, signed char scan_features, signed char scan_points)
		{
			return m_p->start_multi_scan(merge_to_current, scan_marks, scan_features, scan_points);
		}


		/// <summary>
		/// 处理点云
		/// </summary>
		/// <returns>是否成功</returns>
		bool process_data()
		{
			return m_p->process_data();
		}

		/// <summary>
		/// 根据文件全路径导出文件
		/// </summary>
		/// <param name="fullpath">字符串文件全路径</param>
		void export_point_cloud_file(System::String^ fullpath)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(fullpath);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_fullpath = buffer->wchar_to_utf8(wchar_path);
			m_p->export_point_cloud_file(utf8_fullpath);

		}

		/// <summary>
		/// 打开项目
		/// </summary>
		/// <param name="fullpath">字符串全路径</param>
		/// <returns>是否成功</returns>
		bool open_project(System::String^ fullpath)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(fullpath);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_fullpath = buffer->wchar_to_utf8(wchar_path);
			return m_p->open_project(utf8_fullpath);
		}

		/// <summary>
		/// 获取指定组扫描点云数据
		/// </summary>
		/// <param name="pt_clouds">获取的三维点云数据</param>
		/// <param name="index">指定的扫描组序号，起始第一组为0</param>
		void get_scan_data_by_index(vector_h_point_info^ pt_clouds, short index)
		{
			m_p->get_scan_data_by_index(*pt_clouds->m_p, index);
		}

		/// <summary>
		/// 获取指定组扫描点云数据,比上面的方法更快
		/// </summary>
		/// <param name="index">指定的扫描组序号，起始第一组为0</param>
		/// <returns>获取的三维点云数据</returns>
		vector_pos6f^ get_scan_data_by_index(short index)
		{
			vector_pos6f^ ret = gcnew vector_pos6f;
			*ret->m_native_vector = m_p->get_scan_data_by_index(index);
			return ret;
		}


		/// <summary>
		/// 切换并打开指定的相机组
		/// </summary>
		/// <param name="index">相机组序号(0代表第一组)</param>
		/// <returns>是否成功</returns>
		bool open_camera(char index)
		{
			return m_p->open_camera(index);
		}

		/// <summary>
		/// 关闭相机
		/// </summary>
		void close_camera()
		{
			m_p->close_camera();
		}

		/// <summary>
		/// 得到相机是否处于打开状态
		/// </summary>
		/// <returns>是否打开</returns>
		bool get_camera_state()
		{
			return m_p->get_camera_state();
		}

		/// <summary>
		/// 获取全部扫描点云
		/// </summary>
		/// <param name="pt_clouds">点云数据</param>
		void get_scan_data_all(vector_h_point_info^ pt_clouds)
		{
			m_p->get_scan_data_all(*pt_clouds->m_p);
		}

		/// <summary>
		/// 获取全部扫描点云,比上面的方法更快速
		/// </summary>
		/// <returns>点云数据</returns>
		vector_pos6f^ get_scan_data_all()
		{
			vector_pos6f^ ret = gcnew vector_pos6f;
			*ret->m_native_vector = std::move(m_p->get_scan_data_all());
			return ret;
		}

		/// <summary>
		/// 设置光源投射模式
		/// </summary>
		/// <param name="ctrl_code">0:关闭 1:全亮 2:对焦（关闭时不能直接切换到对焦，需要先切换到全亮。）</param>
		/// <returns>是否成功</returns>
		bool set_project_mode(char ctrl_code)
		{
		
			//auto tmp = ctrl_code.ToChar({});
			return m_p->set_project_mode(ctrl_code);
		}

		/// <summary>
		/// 设置采集点云时标记点识别直径范围（在techelgo相机窗口可显示）
		/// </summary>
		/// <param name="min">最小直径</param>
		/// <param name="max">最大直径</param>
		void set_feature_mark_diameters(double min, double max)
		{
			m_p->set_feature_mark_diameters(min, max);
		}

		/// <summary>
		/// 设置相机防抖级别（在techelgo相机窗口可显示）
		/// </summary>
		/// <param name="level">防抖级别(目前之前0 1 2 三种模式 数字越大，防抖能力越强)</param>
		void set_cameras_anti_shake_level(char level)
		{
			m_p->set_cameras_anti_shake_level(level);
		}

		/// <summary>
		/// 获取采集点云的总幅数
		/// </summary>
		/// <returns>采集点云的总幅数</returns>
		short get_total_scan_groups()
		{
			return m_p->get_total_scan_groups();
		}
		
		/// <summary>
		/// 删除全部组数据
		/// </summary>
		void delete_all_scan_groups()
		{
			return m_p->delete_all_scan_groups();
		}

		/// <summary>
		/// 删除指定的扫描组
		/// </summary>
		/// <param name="indices">组序号集合</param>
		/// <returns>是否成功</returns>
		bool delete_scan_groups(array<short>^ indices)
		{
			pin_ptr<short> v = &indices[0];
			short* p = v;
			size_t len = indices->Length;
			return m_p->delete_scan_groups({ p, sizeof(short), len });
		}
		
		/// <summary>
		/// 设置相机的亮度
		/// </summary>
		/// <param name="level">亮度的级别(起始亮度为1，最大为20)</param>
		void set_camera_brightness(char level)
		{
			m_p->set_camera_brightness(level);
		}

		/// <summary>
		/// 调整光源亮度
		/// </summary>
		/// <param name="level">亮度级别</param>
		void adjust_light_brightness(char level)
		{
			m_p->adjust_light_brightness(level);
		}

		/// <summary>
		/// 获取采集标记点
		/// </summary>
		/// <param name="feature_datas">标记点数据</param>
		void get_feature_data(vector_h_point_info^ feature_datas)
		{
			m_p->get_feature_data(*feature_datas->m_p);
		}

		/// <summary>
		/// 得到最后一组标记点数据
		/// </summary>
		/// <param name="feature_datas">标记点数据</param>
		void get_last_feature_data(vector_h_point_info^ feature_datas)
		{
			m_p->get_last_feature_data(*feature_datas->m_p);
		}

		/// <summary>
		/// 得到最后一组扫描数据,get_last_scan_data的超快速版本,返回二进制数据
		/// </summary>
		/// <param name="pt_clouds">返回点云的二进制数据</param>
		void get_last_scan_data_binary(vector_pos6f^ pt_clouds)
		{
			m_p->get_last_scan_data_binary(*pt_clouds->m_native_vector);
		}

		/// <summary>
		/// 类似于start_scan_by_index
		/// 用于把现有的点云数据,做已记录的旋转平移变换,替换到指定组
		/// marks如果不为空,建议针对学习工程,把所有标记点删除后,保存作为扫描模板,避免新识别到的点与示教学习的模板工程的框架点混淆
		/// 常用于把其它软件的扫描数据转移过来,针对多设备联动的情形
		/// </summary>
		/// <param name="group_index">被替换的组序号</param>
		/// <param name="pt_clouds">点云数据,一般从get_last_scan_data_binary获取</param>
		/// <param name="feature_datas">标记点数据,一般为空,要求每一个标记点(point_info)需要够7个数据(x y z nx ny nz r),一般从get_last_feature_data获取</param>
		void replace_scan_data_by_index(short group_index, vector_pos6f^ pt_clouds, vector_h_point_info^ feature_datas)
		{
			m_p->replace_scan_data_by_index(group_index, *pt_clouds->m_native_vector, *feature_datas->m_p);
		}

		/// <summary>
		/// 设置导出网格参数（-1表示不设置，采用默认参数）
		/// </summary>
		/// <param name="mesh_connect">网格密度越大网格越密集 默认为11</param>
		/// <param name="points_noise">点云噪声 越大去噪声能力越强 默认为2</param>
		/// <param name="remove_small_components">删除小组件，越大删除越大 默认为7</param>
		/// <param name="filling_hole">填充孔，基于曲率填充 越大填充孔越大 默认为2</param>
		/// <param name="smooth_level">网格平滑级别,越大越平滑 默认为10</param>
		/// <param name="sharp_level">网格锐利级别,有效范围是[0-5]</param>
		/// <param name="delete_percentage">删除百分比[0-100]</param>
		/// <param name="fill_mark">填充标志点 数值越大填充标记点能力越强 推荐[0-5]</param>
		void set_mesh_parameters(signed char mesh_connect, signed char points_noise, int remove_small_components,
			int filling_hole, signed char smooth_level,signed char sharp_level, signed char delete_percentage,double fill_mark)
		{
			m_p->set_mesh_parameters(mesh_connect, points_noise, remove_small_components, filling_hole, smooth_level,
				sharp_level, delete_percentage, fill_mark);
		}

		/// <summary>
		/// 设置导出网格参数（-1表示不设置，采用默认参数）
		/// </summary>
		/// <param name="enable_absolute">对应于启用绝对,1代表启用,0代表不启用,-1表示不改变当前设置</param>
		/// <param name="filling_hole">对应于填充孔,指平面填充,如果该值>=100000,将最大化平面填充,-1表示不改变当前设置</param>
		/// <param name="refine">对应于精细,-1表示不改变当前设置</param>
		/// <param name="smooth_level">二次网格平滑级别,-1表示不改变当前设置</param>
		void set_mesh_parameters2(char enable_absolute, int filling_hole, int refine, int smooth_level)
		{
			m_p->set_mesh_parameters2(enable_absolute, filling_hole, refine, smooth_level);
		}

		/// <summary>
		/// 设置收缩
		/// </summary>
		/// <param name="shrink">-1表示不改变当前设置</param>
		void set_mesh_parameters3(int shrink)
		{
			m_p->set_mesh_parameters3(shrink);
		}

		/// <summary>
		/// 输出网格数据
		/// </summary>
		/// <param name="fullpath">文件全路径</param>
		void export_mesh_file(System::String^ fullpath)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(fullpath);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_path = buffer->wchar_to_utf8(wchar_path);
			m_p->export_mesh_file(utf8_path);
		}

		/// <summary>
		/// 输出网格文件或网格数据
		/// </summary>
		/// <param name="fullpath">文件全路径,如果该参数为空,将不会输出文件</param>
		/// <param name="mesh">输出网格数据</param>
		void export_mesh_file2(System::String^ fullpath, unique_mesh^ mesh)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(fullpath);
			m_p->export_mesh_file2(wchar_path, *mesh->m_p);
		}
		/// <summary>
		/// 隐藏或显示主窗口
		/// </summary>
		/// <param name="nCmdShow">等同于ShowWindow函数的参数含义</param>
		void main_window_show(WSS nCmdShow)
		{
			m_p->main_window_show((int)nCmdShow);
		}

		/// <summary>
		/// 退出程序
		/// </summary>
		void main_window_close()
		{
			m_p->main_window_close();
		}

		/// <summary>
		/// 显示导出窗口
		/// </summary>
		void export_window_show()
		{
			m_p->export_window_show();
		}

		/// <summary>
		/// 关闭导出窗口
		/// </summary>
		/// <returns>是否成功</returns>
		bool export_window_close()
		{
			return m_p->export_window_close();
		}

		/// <summary>
		/// 设置导出窗口中的去除重叠参数
		/// </summary>
		/// <param name="ro">输入需要设置的参数</param>
		void export_window_set_remove_overlap(unique_remove_overlap^ ro)
		{
			m_p->export_window_set_remove_overlap(*ro->m_p);
		}

		/// <summary>
		/// 用于把扫描的点云数据,做已记录的旋转平移变换,替换到指定组
		/// 如果set_identify_mark_groups指定当前组识别标记点,会增加新识别的标记点进来
		/// 这种情况下,建议针对学习工程,把所有标记点删除后,保存作为扫描模板,避免新识别到的点与示教学习的模板工程的框架点混淆
		/// </summary>
		/// <param name="index">组序号</param>
		void start_scan_by_index(short index)
		{
			m_p->start_scan_by_index(index);
		}

		/// <summary>
		/// 用于把扫描的点云数据,做已记录的旋转平移变换,替换到指定组
		/// 如果set_identify_mark_groups指定当前组识别标记点,会增加新识别的标记点进来
		/// 这种情况下,建议针对学习工程,把所有标记点删除后,保存作为扫描模板,避免新识别到的点与示教学习的模板工程的框架点混淆
		/// 下一次调用前注意调用wait_for_scan_finished
		/// </summary>
		/// <param name="index">组序号</param>
		void start_scan_by_index_after_project_light(short index)
		{
			m_p->start_scan_by_index_after_project_light(index);
		}

		/// <summary>
		/// 通过扫描组序号,得到点云数据以及每个3D点所对应的2D像素坐标
		/// </summary>
		/// <param name="index">扫描组序号</param>
		/// <returns>点云数据,每个点用8个double数表示(x,y,z,n1,n2,n3,px,py),3个位置坐标,3个单位法向量,2个以图片左上角像素中心位置为(0,0)的像素坐标</returns>
		void get_scan_data_with_pixel_pos_by_index(vector_double^ pt_clouds_with_pixel, short index)
		{
			m_p->get_scan_data_with_pixel_pos_by_index(*pt_clouds_with_pixel->m_native_vector, index);
		}

		/// <summary>
		/// 保存当前工程
		/// </summary>
		void save_project()
		{
			m_p->save_project();
		}

		/// <summary>
		/// 自由模式下移动转台的x轴或y轴(单轴转台的话，转动轴是y轴)
		/// </summary>
		/// <param name="degree">转动角度,单位是度</param>
		/// <param name="is_x">是否是x轴</param>
		void free_mode_turntable_move(double degree, bool is_x)
		{
			m_p->free_mode_turntable_move(degree, is_x);
		}

		/// <summary>
		/// 自由模式下无标记点采集
		/// </summary>
		/// <param name="is_turntable">是否是转台，true为转台，否则是机器人</param>
		/// <param name="robot_type">机器人的种类1:abb 2:ur 3:techlego 4:siasun 5:huashu 6:aubo 7:jaka 8:kuka</param>
		/// <param name="ip">机器人作为服务端的IP,若为客户端输入null</param>
		/// <param name="port">机器人连接需要的端口</param>
		void free_mode_no_marker_scan(bool is_turntable, signed char robot_type, System::String^ ip, int port)
		{
			char* utf8_ip;
			if (ip == nullptr)
			{
				utf8_ip = nullptr;
			}
			else
			{
				pin_ptr<const wchar_t> wchar_path = PtrToStringChars(ip);

				bin::stack_object<techlego::h_buffer> object_info;
				bin::h_stack buffer(object_info(alloca(object_info)));

				utf8_ip = buffer->wchar_to_utf8(wchar_path);
			}
			m_p->free_mode_no_marker_scan(is_turntable, robot_type, utf8_ip, port);
		}


		/// <summary>
		/// 自由模式下无标记点采集
		/// </summary>
		/// <param name="is_turntable">是否是转台，true为转台，否则是机器人</param>
		/// <param name="robot_type">机器人的种类1:abb 2:ur 3:techlego 4:siasun 5:huashu 6:aubo 7:jaka 8:kuka</param>
		/// <param name="ip">机器人作为服务端的IP,若为客户端输入nullptr</param>
		/// <param name="port">机器人连接需要的端口</param>
		void free_mode_marker_scan(bool is_turntable, signed char robot_type, System::String^ ip, int port)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(ip);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_ip = buffer->wchar_to_utf8(wchar_path);
			m_p->free_mode_marker_scan(is_turntable, robot_type, utf8_ip, port);
		}

		/// <summary>
		/// 自由模式下与机器人建立通讯，从而可以正常使用move_robot命令。
		/// </summary>
		/// <param name="robot_type">机器人的种类1:abb 2:ur 3:techlego 4:siasun 5:huashu 6:aubo 7:jaka 8:kuka</param>
		/// <param name="ip">机器人作为服务端的IP,若为客户端输入nullptr</param>
		/// <param name="port">机器人连接需要的端口</param>
		void free_mode_connect_robot(signed char robot_type, System::String^ ip, int port)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(ip);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_ip = buffer->wchar_to_utf8(wchar_path);
			m_p->free_mode_connect_robot(robot_type, utf8_ip, port);
		}

		/// <summary>
		/// 自由模式下与机器人建立通讯，从而可以正常使用move_robot命令。这个函数可以返回是否成功建立连接
		/// </summary>
		/// <param name="type">机器人类型</param>
		/// <param name="ip">IP</param>
		/// <param name="port">端口</param>
		/// <returns>是否连接成功</returns>
		bool free_mode_connect_robot(robot_type type, System::String^ ip, int port)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(ip);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_ip = buffer->wchar_to_utf8(wchar_path);
			
			return m_p->free_mode_connect_robot((techlego::robot_type)type, utf8_ip, port);
		}

		/// <summary>
		/// 通过关节角移动机器人到指定位置
		/// </summary>
		/// <param name="pos">各个轴的关节,通常是6个</param>
		/// <param name="as_line">是否是直线运动</param>
		void move_robot_by_robot_six_angle(vector_double^ pos, bool as_line)
		{
			m_p->move_robot_by_robot_six_angle(*pos->m_native_vector, as_line);
		}

		/// <summary>
		/// 通过四元数和XYZ移动机器人到指定位置
		/// </summary>
		/// <param name="ori_xyz">机器人姿态四元数和姿态XYZ</param>
		/// <param name="ref_pos">机器人参照姿态六轴角度</param>
		/// <param name="as_line">是否是直线运动</param>
		void move_robot_by_robot_pos_and_orientation(vector_double^ ori_xyz, vector_double^ ref_pos, bool as_line)
		{
			m_p->move_robot_by_robot_pos_and_orientation(*ori_xyz->m_native_vector, *ref_pos->m_native_vector, as_line);
		}

		/// <summary>
		/// 通过四元数和XYZ移动机器人到指定位置
		/// </summary>
		/// <param name="ori_xyz">机器人姿态四元数和姿态XYZ</param>
		/// <param name="ref_pos">机器人参照姿态六轴角度</param>
		/// <param name="as_line">是否是直线运动</param>
		void move_robot_by_robot_pos_and_orientation2(array<double>^ ori_xyz, array<double>^ ref_pos, bool as_line)
		{
			if (ori_xyz->Length < 7)
				throw;
			if (ref_pos->Length < 6)
				throw;

			pin_ptr<double> ori = &ori_xyz[0];
			pin_ptr<double> ref = &ref_pos[0];
			double* p1 = ori;
			double* p2 = ref;
			m_p->move_robot_by_robot_pos_and_orientation2({ p1, sizeof(double), 7 }, {p2, sizeof(double), 6}, as_line);
		}

		/// <summary>
		/// 开始单次扫描,当扫描完成投光,也就意味着可以移动的时候,立即返回,此时扫描过程仍在继续,目的是提前移动,提高效率
		/// 移动后注意调用wait_for_scan_finished
		/// </summary>
		/// <returns>投光是否正常完成</returns>
		bool start_scan_return_after_project_light()
		{
			return m_p->start_scan_return_after_project_light();
		}

		/// <summary>
		/// 等待扫描结束,常用在start_scan_return_after_project_light调用后,并完成移动,准备触发下一次扫描时
		/// </summary>
		void wait_for_scan_finished()
		{
			m_p->wait_for_scan_finished();
		}

		/// <summary>
		/// 设置特征拼接参数（-1表示不设置，采用默认参数）
		/// </summary>
		/// <param name="model_sampling">模型采样距离（mm）</param>
		/// <param name="scene_sampling">场景采样距离（mm）</param>
		/// <param name="classification_angle">分类角度(度)</param>
		/// <param name="search_ratio">搜索范围,越大越完整,取值范围(0,1]</param>
		/// <param name="model_curvature_sampling">模型曲率采样比例,取值范围(0,1]</param>
		/// <param name="scene_curvature_sampling">场景曲率采样比例,取值范围(0,1]</param>
		void set_feature_align_parameters(double model_sampling, double scene_sampling,
			short classification_angle, double search_ratio, double model_curvature_sampling,
			double scene_curvature_sampling)
		{
			m_p->set_feature_align_parameters(model_sampling, scene_sampling, classification_angle, search_ratio, model_curvature_sampling, scene_curvature_sampling);
		}

		/// <summary>
		/// 设置特征拼接参数
		/// </summary>
		/// <param name="model_sampling_ratio">模型采样比例,nullptr代表不做修改</param>
		/// <param name="scene_sampling_ratio">场景采样比例,nullptr代表不做修改</param>
		/// <param name="model_key_coordinate">模型关键坐标,这个坐标可以为于点云之外,nullptr代表不设置</param>
		void set_feature_align_parameters2(double% model_sampling_ratio, double% scene_sampling_ratio, pos3f^ model_key_coordinate)
		{
			
			double model = model_sampling_ratio;
			double scene = scene_sampling_ratio;
			techlego::pos3f a;
			a.m_x = model_key_coordinate->m_x;
			a.m_y = model_key_coordinate->m_y;
			a.m_z = model_key_coordinate->m_z;
			m_p->set_feature_align_parameters2(&model, &scene, &a);
			
		}

		/// <summary>
		/// 将扫描数据从工程直接导入到特征对齐窗口
		/// </summary>
		/// <param name="reserved_groups_info">是否保存每个组的信息,如果为false,会首先处理点云</param>
		/// <param name="as_reference">是否作为参考数据</param>
		void load_feature_align_data_from_project(bool reserved_groups_info, bool as_reference)
		{
			m_p->load_feature_align_data_from_project(reserved_groups_info, as_reference);
		}

		/// <summary>
		/// 将扫描数据从内存直接导入到特征对齐窗口
		/// </summary>
		/// <param name="points">点云数据（二进制）</param>
		/// <param name="as_reference">是否作为参考数据</param>
		bool load_feature_align_data_from_memory(vector_pos6f^ points, bool as_reference)
		{
			return m_p->load_feature_align_data_from_memory(*points->m_native_vector, as_reference);
		}

		/// <summary>
		/// 将扫描数据从文件直接导入到特征对齐窗口
		/// </summary>
		/// <param name="points_cloud_file">点云文件全路径</param>
		/// <param name="as_reference">是否作为参考数据</param>
		/// <returns>是否成功</returns>
		bool load_feature_align_data_from_file(System::String^ points_cloud_file, bool as_reference)
		{
			pin_ptr<const wchar_t> wchar_path = PtrToStringChars(points_cloud_file);
			return m_p->load_feature_align_data_from_file(wchar_path, as_reference);
		}

		/// <summary>
		/// 特征拼接
		/// </summary>
		/// <param name="res">返回旋转平移结果,成功返回长度是12,失败返回长度为0</param>
		void feature_align(vector_double^ res)
		{
			m_p->feature_align(*res->m_native_vector);
		}

		/// <summary>
		/// 特征拼接
		/// </summary>
		/// <param name="res">输出旋转平移结果</param>
		/// <returns>是否成功</returns>
		bool feature_align(pose_3d^ res)
		{
			return m_p->feature_align(*res->m_p);
		}

		/// <summary>
		/// 特征拼接,indices.size()/double(*sample_count)代表匹配率,可用于检测匹配正确性
		/// </summary>
		/// <param name="res">输出旋转平移结果</param>
		/// <param name="error">拟合误差,单位是距离</param>
		/// <param name="indices">参考数据中,匹配上的点序号,如果拼接参数中采样移动数据被勾选,表示移动数据中,匹配上的点序号</param>
		/// <param name="sample_count">输出实际采样数量,techlego系统版本不够的情况下,会抛出异常.如果为nullptr,不输出</param>
		/// <returns>是否成功</returns>
		bool feature_align(pose_3d^ res, double% error, vector_int^ indices, int% sample_count)
		{
			double err = error;
			pin_ptr<int> sample = &sample_count;
			bool ret = m_p->feature_align(*res->m_p, err, *indices->m_native_vector, sample);
			error = err;
			
			return ret;
		}

		/// <summary>
		/// 特征拼接
		/// </summary>
		/// <param name="res">输出旋转平移结果</param>
		/// <param name="error">拟合误差,单位是距离</param>
		/// <param name="indices">参考数据中,匹配上的点序号,如果拼接参数中采样移动数据被勾选,表示移动数据中,匹配上的点序号</param>
		/// <returns>是否成功</returns>
		bool feature_align(pose_3d^ res, double% error, vector_int^ indices)
		{
			double err = error;
			bool ret = m_p->feature_align(*res->m_p, err, *indices->m_native_vector);
			error = err;
			return ret;
		}

		/// <summary>
		/// 设置特征拼接修正参数，设置启用之后feature_align自动进行拼接修正（-1表示不设置，采用默认参数）
		/// </summary>
		/// <param name="is_enable">是否启用</param>
		/// <param name="min_connection">最小连接距离</param>
		/// <param name="max_connection">最大连接距离</param>
		/// <param name="iterations">迭代次数</param>
		/// <param name="is_sample_reference">从参考数据中采样</param>
		void set_feature_align_correct_parameters(bool is_enable, double min_connection,
			double max_connection, int iterations, bool is_sample_reference)
		{
			m_p->set_feature_align_correct_parameters(is_enable, min_connection, max_connection, iterations, is_sample_reference);
		}

		/// <summary>
		/// 与上面的函数含义相同,能设置更多的参数
		/// </summary>
		/// <param name="p">特征拼接修正参数</param>
		void set_feature_align_correct_parameters(unique_feature_align_correct_parameters^ p)
		{
			m_p->set_feature_align_correct_parameters(*p->m_p);
		}

		/// <summary>
		/// 迭代点云优化位姿,indices.size()/double(*sample_count)代表匹配率,可用于检测匹配正确性
		/// </summary>
		/// <param name="initial_poses">初始近似位姿,允许多个,返回会选择一个最优的</param>
		/// <param name="res">输出位姿</param>
		/// <param name="error">误差,单位是距离</param>
		/// <param name="indices">参考数据中,匹配上的点序号,如果拼接参数中采样移动数据被勾选,表示移动数据中,匹配上的点序号</param>
		/// <param name="sample_count">输出实际采样数量,techlego系统版本不够的情况下,会抛出异常.如果为nullptr,不输出</param>
		/// <returns>是否成功</returns>
		bool icp_align(array<pose_3d^>^ initial_poses, pose_3d^ res, double% error, vector_int^ indices, int% sample_count)
		{
			size_t len = initial_poses->Length;
			techlego::pose_3d* arrptr = new techlego::pose_3d[len];
			for (int i = 0; i < len; i++)
			{
				arrptr[i] = *initial_poses[i]->m_p;
			}
			double err = error;
			pin_ptr<int> sample = &sample_count;
			bool ret = m_p->icp_align({ &arrptr[0], sizeof(techlego::pose_3d), len }, *res->m_p, err, *indices->m_native_vector, sample);
			error = err;
			sample_count = *sample;
			for (int i = 0; i < len; i++)
			{
				*initial_poses[i]->m_p = arrptr[i];
			}
			return ret;
		}

		/// <summary>
		/// 迭代点云优化位姿
		/// </summary>
		/// <param name="initial_poses">初始近似位姿,允许多个,返回会选择一个最优的</param>
		/// <param name="res">输出位姿</param>
		/// <param name="error">误差,单位是距离</param>
		/// <param name="indices">参考数据中,匹配上的点序号,如果拼接参数中采样移动数据被勾选,表示移动数据中,匹配上的点序号</param>
		/// <returns>是否成功</returns>
		bool icp_align(array<pose_3d^>^ initial_poses, pose_3d^ res, double% error, vector_int^ indices)
		{
			size_t len = initial_poses->Length;
			techlego::pose_3d* arrptr = new techlego::pose_3d[len];
			for (int i = 0; i < len; i++)
			{
				arrptr[i] = *initial_poses[i]->m_p;
			}
			double err = error;
			bool ret = m_p->icp_align({ &arrptr[0], sizeof(techlego::pose_3d), len }, *res->m_p, err, *indices->m_native_vector);
			error = err;
			for (int i = 0; i < len; i++)
			{
				*initial_poses[i]->m_p = arrptr[i];
			}
			return ret;

		}

		/// <summary>
		/// 迭代点云优化位姿,上面函数的简版
		/// </summary>
		/// <param name="initial_poses">初始近似位姿,允许多个,返回会选择一个最优的</param>
		/// <param name="res">输出位姿</param>
		/// <returns>是否成功</returns>
		bool icp_align(array<pose_3d^>^ initial_poses, pose_3d^ res)
		{
			size_t len = initial_poses->Length;
			techlego::pose_3d* arrptr = new techlego::pose_3d[len];
			for (int i = 0; i < len; i++)
			{
				arrptr[i] = *initial_poses[i]->m_p;
			}
			bool ret = m_p->icp_align({ &arrptr[0], sizeof(techlego::pose_3d), len}, *res->m_p);
			for (int i = 0; i < len; i++)
			{
				*initial_poses[i]->m_p = arrptr[i];
			}
			return ret;

		}

		/// <summary>
		/// 使用给定的初始旋转平移,进行icp优化迭代,返回对应的旋转平移.
		/// </summary>
		/// <param name="res">返回的RT</param>
		/// <param name="error">返回的误差</param>
		/// <param name="ref_match_index">参考数据匹配序号</param>
		/// <param name="rt_ori">给定的初始RT</param>
		/// <param name="sample_by_group">匹配点对的时候是否是约束在组内匹配</param>
		/// <param name="min_dist">匹配点对的时候的最小距离,这个距离并不直接影响匹配误差</param>
		/// <param name="max_dist">匹配点对的时候的最大距离,这个距离并不直接影响匹配误差</param>
		/// <param name="iterations">搜索次数,增加次数有助于结果收敛</param>
		/// <param name="sample_count">随机采样数量</param>
		/// <param name="use_normal_distance">是否以法向距离作为评判标准,针对面匹配,设为true,针对边缘匹配,设置为false</param>
		/// <param name="sample_from_reference">sample_count参数的随机采样是否从参考数据中取得,false代表从移动数据中采样</param>
		void icp_align(vector_double^ res, double% error, vector_int^ ref_match_index,
			vector_double^ rt_ori, bool sample_by_group, double min_dist,
			double max_dist, int iterations, int sample_count,
			bool use_normal_distance, bool sample_from_reference)
		{
			double err_point = error;
			m_p->icp_align(*res->m_native_vector, err_point, *ref_match_index->m_native_vector, *rt_ori->m_native_vector,
				sample_by_group, min_dist, max_dist, iterations, sample_count, use_normal_distance, sample_from_reference);
			error = err_point;
		}

		/// <summary>
		/// 移动对齐数据到采集组
		/// </summary>
		void convert_align_data_to_scan_groups()
		{
			m_p->convert_align_data_to_scan_groups();
		}

		/// <summary>
		/// 合并工程,把工程合并到当前工程中
		/// </summary>
		/// <param name="project_name">工程路径名称</param>
		void merge_project(System::String^ project_name)
		{
			pin_ptr<const wchar_t> str_project_name = PtrToStringChars(project_name);
			m_p->merge_project(str_project_name);
		}

		/// <summary>
		/// 这个调用会在插件中处理,跟插件进行通讯
		/// </summary>
		/// <param name="res">自定义输出数据</param>
		/// <param name="id">消息ID,唯一标识,避免重复,对应于GUID</param>
		/// <param name="input">自定义输入数据</param>
		void call_plugin(vector_char^ res, GUID id, vector_char^ input)
		{
			m_p->call_plugin(*res->m_native_vector, id, *input->m_native_vector);
		}

		/// <summary>
		/// 类似于replace_scan_data_by_index
		/// 用于把现有的点云数据,不做旋转平移变换,直接替换到指定组
		/// marks如果不为空,建议针对学习工程,把所有标记点删除后,保存作为扫描模板,避免新识别到的点与示教学习的模板工程的框架点混淆
		/// 常用于把其它软件的扫描数据转移过来,针对多设备联动的情形
		/// </summary>
		/// <param name="group_index">被替换的组序号</param>
		/// <param name="pt_clouds">点云数据</param>
		/// <param name="feature_datas">标记点数据,一般为空,要求每一个标记点(point_info)需要够7个数据(x y z nx ny nz r),一般从get_last_feature_data获取</param>
		void replace_scan_data_by_index_without_rt(short group_index, vector_pos6f^ pt_clouds, vector_h_point_info^ feature_datas)
		{
			m_p->replace_scan_data_by_index_without_rt(group_index, *pt_clouds->m_native_vector, *feature_datas->m_p);
		}

		/// <summary>
		/// 借助转台的自动扫描
		/// </summary>
		/// <param name="degree">转台单次旋转角度</param>
		void auto_scan_by_turntable(short degree)
		{
			m_p->auto_scan_by_turntable(degree);
		}

		/// <summary>
		/// 设置相机标定参数
		/// </summary>
		/// <param name="rows">标定靶行数</param>
		/// <param name="columns">标定靶列数</param>
		/// <param name="temperature">温度参数</param>
		/// <param name="x_size">标定靶单个格长</param>
		/// <param name="y_size">标定靶单个格宽</param>
		/// <param name="thermal_factor">标定靶热胀系数</param>
		/// <param name="use_calibration_file">是否采用标定靶校准文件</param>
		/// <param name="calibration_file_path">标定靶校准文件全路径（utf8编码）</param>
		/// <param name="finetune_file_path">精细较准数据保存路径（utf8编码）null时候采用系统默认路径</param>
		void set_camera_calibration_para(int rows, int columns, double temperature,
			double x_size, double y_size, double thermal_factor,
			bool use_calibration_file, System::String^ calibration_file_path,
			System::String^ finetune_file_path)
		{
			char* utf8_str_finetune_file_path;
			bin::stack_object<techlego::h_buffer> object_info;
			if (finetune_file_path == nullptr)
			{
				utf8_str_finetune_file_path = nullptr;
			}
			else
			{
				pin_ptr<const wchar_t> str_finetune_file_path = PtrToStringChars(finetune_file_path);
				bin::h_stack buffer2(object_info(alloca(object_info)));
				utf8_str_finetune_file_path = buffer2->wchar_to_utf8(str_finetune_file_path);

			}
			pin_ptr<const wchar_t> str_calibration_file_path = PtrToStringChars(calibration_file_path);
			bin::h_stack buffer1(object_info(alloca(object_info)));
			
			char* utf8_str_calibration_file_path = buffer1->wchar_to_utf8(str_calibration_file_path);

			m_p->set_camera_calibration_para(rows, columns, temperature, x_size, y_size, thermal_factor, use_calibration_file, utf8_str_calibration_file_path, utf8_str_finetune_file_path);
		}

		/// <summary>
		/// 执行单组标定动作
		/// </summary>
		/// <param name="index">标定的组序号 正常标定为5组标定[1-5]</param>
		/// <returns>是否成功</returns>
		bool calibration_by_index(unsigned char index)
		{
			return m_p->calibration_by_index(index);
		}

		/// <summary>
		/// 标定解算
		/// </summary>
		/// <param name="is_wait_finish">是否等待解算完成在返回</param>
		void calibration_resolve(bool is_wait_finish)
		{
			m_p->calibration_resolve(is_wait_finish);
		}

		/// <summary>
		/// 改变指定组点云坐标（结合机器人）
		/// </summary>
		/// <param name="index">点云组序号</param>
		/// <param name="q4_xyz">机器人四元数和xyz(当扫描仪在机器人外部时，请输入{1,0,0,0,0,0,0})</param>
		/// <param name="handy_eye_file">手眼标定文件(utf8全路径)</param>
		void change_point_clouds_coordinate_by_index(short index, vector_double q4_xyz,
			System::String^ handy_eye_file)
		{
			pin_ptr<const wchar_t> str_handy_eye_file = PtrToStringChars(handy_eye_file);

			bin::stack_object<techlego::h_buffer> object_info;
			bin::h_stack buffer(object_info(alloca(object_info)));

			char* utf8_str_handy_eye_file = buffer->wchar_to_utf8(str_handy_eye_file);
			m_p->change_point_clouds_coordinate_by_index(index, *q4_xyz.m_native_vector, utf8_str_handy_eye_file);

		}

		/// <summary>
		/// 改变指定组点云坐标(结合机器人),手眼标定文件需要提前加载
		/// </summary>
		/// <param name="index">点云组序号</param>
		/// <param name="q4_xyz">机器人四元数和xyz(当扫描仪在机器人外部时，使用默认值即可</param>
		void change_point_clouds_coordinate_by_index2(short index, array<double>^ q4_xyz)
		{
			if (q4_xyz->Length < 7)
				throw;
			pin_ptr<double> q4 = &q4_xyz[0];
			double* p1 = q4;
			m_p->change_point_clouds_coordinate_by_index2(index, {p1, sizeof(double), 7});
		}

		/// <summary>
		/// 改变指定组点云坐标(结合机器人),手眼标定文件需要提前加载,q4_xyz使用默认值的接口
		/// </summary>
		/// <param name="index">点云组序号</param>
		void change_point_clouds_coordinate_by_index2(short index)
		{
			m_p->change_point_clouds_coordinate_by_index2(index);
		}

		/// <summary>
		/// 处理并得到机械手坐标系下的所有点云,坐标通过指定的扫描组进行转换(通常该扫描组选择物体的中心位置附近),手眼标定文件需要提前加载.
		/// </summary>
		/// <param name="index">点云组序号,作为转换基准</param>
		/// <param name="q4_xyz">选取的点云组对应的机器人四元数和xyz,当扫描仪在机器人外部时,使用默认值即可</param>
		/// <returns>变换处理后的点云</returns>
		vector_pos6f^ get_robot_based_all_point_cloud(short index, array<double>^ q4_xyz)
		{
			if (q4_xyz->Length < 7)
				throw;
			pin_ptr<double> q4 = &q4_xyz[0];
			double* p1 = q4;
			vector_pos6f^ ret = gcnew vector_pos6f;
			*ret->m_native_vector = std::move(m_p->get_robot_based_all_point_cloud(index, { p1, sizeof(double), 7 }));
			return ret;
		}


		/// <summary>
		/// 处理并得到机械手坐标系下的所有点云,坐标通过指定的扫描组进行转换(通常该扫描组选择物体的中心位置附近),手眼标定文件需要提前加载.q4_xyz使用默认接口
		/// </summary>
		/// <param name="index">点云组序号,作为转换基准</param>
		/// <returns>变换处理后的点云</returns>
		vector_pos6f^ get_robot_based_all_point_cloud(short index)
		{
			vector_pos6f^ ret = gcnew vector_pos6f;
			*ret->m_native_vector = std::move(m_p->get_robot_based_all_point_cloud(index));
			return ret;
		}

		/// <summary>
		/// 处理并移动个机械手坐标系下的所有点云,坐标通过指定的扫描组进行转换(通常该扫描组选择物体的中心位置附近),手眼标定文件需要提前加载.
		/// </summary>
		/// <param name="index">点云组序号,作为转换基准</param>
		/// <param name="q4_xyz">选取的点云组对应的机器人四元数和xyz,当扫描仪在机器人外部时,使用默认值即可</param>
		/// <param name="as_reference">是否作为参考数据移动到手动拼接窗口</param>
		void move_robot_based_all_point_cloud(short index, array<double>^ q4_xyz, bool as_reference)
		{
			if (q4_xyz->Length < 7)
				throw;
			pin_ptr<double> q4 = &q4_xyz[0];
			double* p1 = q4;
			m_p->move_robot_based_all_point_cloud(index, { p1, sizeof(double), 7 }, as_reference);
		}
		/// <summary>
		/// as_reference为默认参数
		/// </summary>
		/// <param name="index">点云组序号,作为转换基准</param>
		/// <param name="q4_xyz">选取的点云组对应的机器人四元数和xyz,当扫描仪在机器人外部时,使用默认值即可</param>
		void move_robot_based_all_point_cloud(short index, array<double>^ q4_xyz)
		{
			if (q4_xyz->Length < 7)
				throw;
			pin_ptr<double> q4 = &q4_xyz[0];
			double* p1 = q4;
			m_p->move_robot_based_all_point_cloud(index, { p1, sizeof(double), 7 });
		}
		/// <summary>
		/// q4_xyz，as_reference为默认参数
		/// </summary>
		/// <param name="index">点云组序号,作为转换基准</param>
		void move_robot_based_all_point_cloud(short index)
		{
			m_p->move_robot_based_all_point_cloud(index);
		}

		/// <summary>
		/// 加载手眼标定文件
		/// </summary>
		/// <param name="handy_eye_file">文件路径</param>
		void load_hand_eye_file(System::String^ handy_eye_file)
		{
			pin_ptr<const wchar_t> str_file = PtrToStringChars(handy_eye_file);
			m_p->load_hand_eye_file(str_file);
		}

		/// <summary>
		/// 得到当前手眼标定数据
		/// </summary>
		/// <param name="data">输出手眼标定数据</param>
		/// <returns>是否成功</returns>
		bool get_current_hand_eye_calibrate_data(hand_eye_data^ data)
		{
			return m_p->get_current_hand_eye_calibrate_data(*data->m_p);
		}

		/// <summary>
		/// 重置转台当前位置为0
		/// </summary>
		void reset_rotations()
		{
			m_p->reset_rotations();
		}

		/// <summary>
		/// 设置机器人/转台模式,扫描完成后是否复位
		/// </summary>
		/// <param name="b">自动扫描结束后是否复位</param>
		void set_reset_pos_after_scan(bool b)
		{
			m_p->set_reset_pos_after_scan(b);
		}

		/// <summary>
		/// 得到转台xy轴当前的位置
		/// </summary>
		/// <param name="res">当前转台的位置,通常是2个,分别代表x轴和y轴,单位是度</param>
		void get_turntable_pos(vector_double^ res)
		{
			m_p->get_turntable_pos(*res->m_native_vector);
		}

		/// <summary>
		/// 获取手动拼接窗口的拼接结果
		/// </summary>
		/// <param name="pose_out">输出位姿数据,满足:参考数据(手动拼接里的右侧窗口)所在的坐标系下的坐标=pose_out.m_r*移动数据(手动拼接里的左侧窗口)所在的坐标系下的坐标+pose_out.m_t</param>
		/// <returns>是否成功</returns>
		bool manual_align_window_get_result(pose_3d^ pose_out)
		{
			return m_p->manual_align_window_get_result(*pose_out->m_p);
		}

		/// <summary>
		/// 移动转台到零位,该方法避免了浮点数的积累误差
		/// </summary>
		/// <param name="is_x">是否是x轴</param>
		void turntable_move_to_zero(bool is_x)
		{
			m_p->turntable_move_to_zero(is_x);
		}

		/// <summary>
		/// 得到整体扫描特征,含有半径信息,需要导出窗口处于显示状态.如果不存在半径(例如勾选识别纹理特征),返回的半径是小于零的.如果不存在法向(例如勾选识别纹理特征),返回的法向是3个0
		/// </summary>
		/// <param name="marks">得到的整体扫描特征</param>
		void get_mark_data(vector_h_mark_info^ marks)
		{
			m_p->get_mark_data(*marks->m_p);
		}

		/// <summary>
		/// 获取采集时世界坐标系相对于左相机的旋转平移,也就是,世界坐标系下的坐标=R*左相机坐标系下的坐标+T
		/// </summary>
		/// <param name="index">扫描组序号</param>
		/// <param name="rt">输出旋转平移参数,前9个是旋转,后3个是平移</param>
		void get_camera_rt_by_group_index(short index, array<double>^ rt)
		{
			if (rt->Length < 12)
				throw;
			pin_ptr<double> rt_ptr = &rt[0];
			double* p1 = rt_ptr;
			m_p->get_camera_rt_by_group_index(index, { p1, sizeof(double), 12 });
		}

		/// <summary>
		/// 选中孤立点
		/// </summary>
		/// <param name="level">级别,越高,选中的孤立点越多</param>
		void select_isolated_points(unsigned char level)
		{
			m_p->select_isolated_points(level);
		}

		/// <summary>
		/// 获取选中的点云
		/// </summary>
		/// <param name="buffer">会首先清除,然后输出选中的点云</param>
		array<pos6f>^ get_select_points(unique_buffer^ buffer)
		{
			auto a = m_p->get_select_points(*buffer->m_p);
			array<pos6f>^ ptr = gcnew cli::array<pos6f>(a.m_count);
			for (int i = 0; i < a.m_count; i++)
			{
				ptr[i].m_nx = a[i].m_nx;
				ptr[i].m_ny = a[i].m_ny;
				ptr[i].m_nz = a[i].m_nz;
				ptr[i].m_x = a[i].m_x;
				ptr[i].m_y = a[i].m_y;
				ptr[i].m_z = a[i].m_z;
			}
			
			return ptr;
		}

		/// <summary>
		/// 删除选中的点云
		/// </summary>
		void remove_selected_points()
		{
			m_p->remove_selected_points();
		}

		/// <summary>
		/// 设置采集菜单下的参数窗口
		/// </summary>
		/// <param name="cp">参数窗口对应的各项设置</param>
		void collect_params_window_set(unique_collect_parameters^ cp)
		{
			m_p->collect_params_window_set(*cp->m_p);
		}

		/// <summary>
		/// 设置最高灵敏度
		/// </summary>
		void set_highest_sensitivity()
		{
			m_p->set_highest_sensitivity();
		}

		/// <summary>
		/// 得到与扫描灵敏度相关的所有参数,可用于设置最高灵敏度之前的备份,然后进行恢复
		/// </summary>
		/// <param name="sp">输出扫描灵敏度相关的所有参数</param>
		void get_sensitivity_param(unique_sensitivity_param^ sp)
		{
			m_p->get_sensitivity_param(*sp->m_p);
		}

		/// <summary>
		/// 设置与扫描灵敏度相关的所有参数,可用于恢复设置最高灵敏度之前的备份
		/// </summary>
		/// <param name="sp">输入扫描灵敏度相关的所有参数</param>
		/// <returns>是否成功</returns>
		bool set_sensitivity_param(unique_sensitivity_param^ sp)
		{
			return m_p->set_sensitivity_param(*sp->m_p);
		}

		/// <summary>
		/// 得到机器人各轴的位置
		/// </summary>
		/// <param name="pos">输出各轴的位置</param>
		void get_robot_pos(vector_double^ pos)
		{
			m_p->get_robot_pos(*pos->m_native_vector);
		}

		/// <summary>
		/// 由关节位置转换到末端位姿
		/// </summary>
		/// <param name="input">输入关节位置</param>
		/// <param name="output">输出位姿</param>
		/// <returns>是否成功</returns>
		bool robot_joint_pos_to_orientation(array<double>^ input, pose_3d^ output)
		{
			pin_ptr<double> input_ptr = &input[0];
			double* p = input_ptr;
			size_t len = input->Length;
			return m_p->robot_joint_pos_to_orientation({ p,sizeof(double), len}, *output->m_p);
		}

		/// <summary>
		/// 移动机器人到指定位姿
		/// </summary>
		/// <param name="pose">位姿</param>
		/// <param name="ref_pos">参考各轴位置,避免多解</param>
		/// <param name="as_line">是否是直线移动</param>
		/// <returns>是否成功</returns>
		bool move_robot_to_pose(pose_3d^ pose, array<double>^ ref_pos, bool as_line)
		{
			pin_ptr<double> ref_pos_ptr = &ref_pos[0];
			double* p = ref_pos_ptr;
			size_t len = ref_pos->Length;
			return m_p->move_robot_to_pose(*pose->m_p, { p, sizeof(double), len}, as_line);
		}

		/// <summary>
		/// 移动机器人到指定位姿,以机器人当前各轴位置作为参考
		/// </summary>
		/// <param name="pose">位姿</param>
		/// <param name="as_line">是否是直线移动</param>
		/// <returns>是否成功</returns>
		bool move_robot_to_pose(pose_3d_view pose, bool as_line)
		{
			return m_p->move_robot_to_pose(*pose.m_p, as_line);
		}

		/// <summary>
		/// 进行一次扫描,转换为大地坐标系,并作为参考数据
		/// </summary>
		/// <returns>是否成功</returns>
		bool scan_to_reference()
		{
			return m_p->scan_to_reference();
		}

		/// <summary>
		/// 进行一次标记点扫描,转换为大地坐标系,并作为参考数据
		/// </summary>
		/// <param name="coded">true代表采集编码点,false代表采集非编码点</param>
		/// <returns>是否成功</returns>
		bool scan_marks_to_reference(bool coded)
		{
			return m_p->scan_marks_to_reference(coded);
		}

		/// <summary>
		/// 得到当前是否存在未拼接数据
		/// </summary>
		/// <returns>是否存在未拼接数据</returns>
		bool has_unalign_group()
		{
			return m_p->has_unalign_group();
		}

		/// <summary>
		/// 设置机器人末端的最大平动速度
		/// </summary>
		/// <param name="max_speed">最大速度,单位是mm/s</param>
		/// <returns>是否成功设置</returns>
		bool set_robot_global_end_max_line_speed(double max_speed)
		{
			return m_p->set_robot_global_end_max_line_speed(max_speed);
		}

		/// <summary>
		/// 设置机器人末端的最大转动速度
		/// </summary>
		/// <param name="max_speed">最大角速度,单位是°/s</param>
		/// <returns>是否成功设置</returns>
		bool set_robot_global_end_max_angle_speed(double max_speed)
		{
			return m_p->set_robot_global_end_max_angle_speed(max_speed);
		}

		/// <summary>
		/// 设置静默模式,系统会禁用大部分提示对话框
		/// </summary>
		void set_silent_mode()
		{
			m_p->set_silent_mode();
		}

		/// <summary>
		/// 对应于机器人菜单,计算旋转平移命令
		/// </summary>
		/// <param name="rt">旋转平移</param>
		/// <returns>是否成功</returns>
		bool robot_calibrate_compute_rt(pose_3d^ rt)
		{
			return m_p->robot_calibrate_compute_rt(*rt->m_p);
		}

		/// <summary>
		/// 类似于机器人菜单,计算旋转平移命令,但用输入的两个位姿进行计算,而不是两次扫描的拼接数据
		/// </summary>
		/// <param name="rt">输出位姿,用于修正工程和手眼标定数据</param>
		/// <param name="rt1">输入之前留存的数据,满足:左相机坐标系下的坐标=rt1.m_r*某固定坐标系下的坐标+rt1.m_t</param>
		/// <param name="rt2">输入系统变动后的数据,满足:左相机坐标系下的坐标=rt2.m_r*某固定坐标系下的坐标+rt2.m_t</param>
		/// <returns>是否成功</returns>
		bool robot_calibrate_compute_rt2(pose_3d^ rt, pose_3d^ rt1, pose_3d^ rt2)
		{
			return m_p->robot_calibrate_compute_rt2(*rt->m_p, *rt1->m_p, *rt2->m_p);
		}

		/// <summary>
		/// 对应于机器人菜单,用旋转平移较准工程命令
		/// </summary>
		/// <returns>是否成功</returns>
		bool robot_calibrate_project_by_rt()
		{
			return m_p->robot_calibrate_project_by_rt();
		}

		/// <summary>
		/// 对应于机器人菜单,用旋转平移较准手眼命令
		/// </summary>
		/// <returns>是否成功</returns>
		bool robot_calibrate_hand_eye_by_rt()
		{
			return m_p->robot_calibrate_hand_eye_by_rt();
		}

		/// <summary>
		/// 得到左右摄像机内参
		/// </summary>
		/// <param name="intrin">输出内参</param>
		/// <param name="group_index">扫描组序号</param>
		/// <returns>是否成功</returns>
		bool get_camera_calibration_intrinsic_parameters(array<camera_para2^>^ intrin, unsigned short group_index)
		{
			if (intrin->Length < 2)
				throw;
			techlego::camera_para2* arrptr = new techlego::camera_para2[2];
			arrptr[0] = *intrin[0]->m_p;
			arrptr[1] = *intrin[1]->m_p;
			bool ret = m_p->get_camera_calibration_intrinsic_parameters({ &arrptr[0], sizeof(techlego::camera_para2), 2}, group_index);
			*(intrin[0]->m_p) = arrptr[0];
			*(intrin[1]->m_p) = arrptr[1];
			return ret;
		}

		/// <summary>
		/// 得到右摄像机相对于左摄像机的外参
		/// </summary>
		/// <param name="extrin">输出外参,满足:右相机坐标系下的坐标=extrin.m_r*(左相机坐标系下的坐标-extrin.m_t)</param>
		/// <param name="group_index">扫描组序号</param>
		/// <returns>是否成功</returns>
		bool get_camera_calibration_extrinsic_parameters(pose_3d^ extrin, unsigned short group_index)
		{
			return m_p->get_camera_calibration_extrinsic_parameters(*extrin->m_p, group_index);
		}

		/// <summary>
		/// 手眼标定
		/// </summary>
		/// <param name="input">输入5组标定数据</param>
		/// <param name="eye_in_hand">眼是否在手上</param>
		/// <returns>手眼标定是否成功</returns>
		bool do_hand_eye_calibrate(array<hand_eye_input^>^ input, bool eye_in_hand)
		{
			if (input->Length < 5)
				throw;
			techlego::hand_eye_input arrptr[5];
			for (int i = 0; i < 5; i++)
			{
				arrptr[i] = *input[i]->m_p;
			}
			bool ret = m_p->do_hand_eye_calibrate({ arrptr,sizeof(techlego::hand_eye_input), 5}, eye_in_hand);

			return ret;
		}

		/// <summary>
		/// 保存手眼标定数据到文件
		/// </summary>
		/// <param name="full_name">保存文件的全路径</param>
		/// <returns>是否保存成功</returns>
		bool save_hand_eye_calibrate(System::String^ full_name)
		{
			pin_ptr<const wchar_t> str_full_name = PtrToStringChars(full_name);
			return m_p->save_hand_eye_calibrate(str_full_name);
		}

		/// <summary>
		/// 得到扫描组的GUID
		/// </summary>
		/// <param name="group_index">扫描组序号</param>
		/// <param name="guid">输出GUID字符串</param>
		void get_guid_by_group_index(unsigned short group_index, unique_buffer^ guid)
		{
			m_p->get_guid_by_group_index(group_index, *guid->m_p);
		}

		/// <summary>
		/// 得到拍摄标定板时,标定板坐标系下的坐标如何转换到左相机坐标系下的坐标
		/// </summary>
		/// <returns>返回转换关系,因为标定时有多个拍摄图片,所以有多组数据</returns>
		vector_pose_3d^ get_calibration_target_rt_to_left_camera()
		{
			
			bin::vector<techlego::pose_3d> temp = m_p->get_calibration_target_rt_to_left_camera();
			vector_pose_3d^ ret = gcnew vector_pose_3d;

			*ret->m_native_vector = std::move(temp);
			return ret;
		}

		/// <summary>
		/// 数据从手动拼接窗口转移到扫描组
		/// </summary>
		/// <param name="from_reference">是否从参考数据窗口转移数据</param>
		void moving_data_to_scan_group(bool from_reference)
		{
			m_p->moving_data_to_scan_group(from_reference);
		}

		/// <summary>
		/// 清空系统错误消息记录
		/// </summary>
		void reset_error_msg()
		{
			m_p->reset_error_msg();
		}

		/// <summary>
		/// 得到当前错误消息,如果为空,说明没有错误
		/// </summary>
		/// <param name="msg">输出错误消息</param>
		void get_error_msg(unique_buffer^ msg)
		{
			m_p->get_error_msg(*msg->m_p);
		}

		/// <summary>
		/// 获取相机温度,部分设备具有温度传感器
		/// </summary>
		/// <param name="camera_index">0,1分别代表左右相机</param>
		/// <param name="tem">输出温度</param>
		/// <returns>是否成功</returns>
		bool get_camera_temperature(unsigned char camera_index, double% tem)
		{
			double a = tem;
			bool ret = m_p->get_camera_temperature(camera_index, a);
			tem = a;
			return ret;

		}

		/// <summary>
		/// 绑定机器人位姿到扫描组
		/// </summary>
		/// <param name="group_index">已存在的扫描组序号</param>
		/// <returns>是否成功绑定</returns>
		bool bind_robot_pose_to_scaned_group(unsigned short group_index)
		{
			return m_p->bind_robot_pose_to_scaned_group(group_index);
		}

		/// <summary>
		/// 仅采集标志点到当前最后一组,需要提前投射全白(蓝)光,如果参数为false,这种采集可能出现"飞点",不如扫描识别准确,优势是不用投射光栅
		/// </summary>
		/// <param name="detect_coded">true代表采集编码点,否则是非编码点</param>
		/// <returns>是否成功</returns>
		bool collect_marks_only(bool detect_coded)
		{
			return m_p->collect_marks_only(detect_coded);
		}

		/// <summary>
		/// 显示物体和场景的拼接3D视觉效果
		/// </summary>
		/// <param name="pose">输入位姿</param>
		void manual_align_window_show_result(pose_3d^ pose)
		{
			m_p->manual_align_window_show_result(*pose->m_p);
		}

		/// <summary>
		/// 导出框架工程,框架工程包做了整体拼接修正并删除所有点云,会减少文件体积并提升无标记点采集的数据处理效率
		/// </summary>
		/// <param name="full_name">包含路径的文件名</param>
		/// <returns>是否成功</returns>
		bool export_project_as_frame(System::String^ full_name)
		{
			pin_ptr<const wchar_t> str_full_name = PtrToStringChars(full_name);
			return m_p->export_project_as_frame(str_full_name);
		}


	};

	public enum struct create_process_result :char 
	{
		/// <summary>
		/// 失败
		/// </summary>
		m_failed = techlego::create_process_result::m_failed,
		/// <summary>
		/// 进程已存在
		/// </summary>
		m_already_exist = techlego::create_process_result::m_already_exist,
		/// <summary>
		/// 创建了新进程
		/// </summary>
		m_new_process = techlego::create_process_result::m_new_process
	};
	 
	public enum class WSS :int
	{
		HIDE = SW_HIDE,
		SHOWNORMAL = SW_SHOWNORMAL,
		NORMAL = SW_NORMAL,
		SHOWMINIMIZED = SW_SHOWMINIMIZED,
		SHOWMAXIMIZED = SW_SHOWMAXIMIZED,
		MAXIMIZE = SW_MAXIMIZE,
		SHOWNOACTIVATE = SW_SHOWNOACTIVATE,
		SHOW = SW_SHOW,
		MINIMIZE = SW_MINIMIZE,
		SHOWMINNOACTIVE = SW_SHOWMINNOACTIVE,
		SHOWNA = SW_SHOWNA,
		RESTORE = SW_RESTORE,
		SHOWDEFAULT = SW_SHOWDEFAULT,
		FORCEMINIMIZE = SW_FORCEMINIMIZE,
		MAX = SW_MAX
	};

	namespace am
	{

		public value struct idle_handling
		{
			/// <summary>
			/// no_blocking_wait_for_handle有时会仍然阻塞,该方法用于替代no_blocking_wait_for_handle
			/// </summary>
			/// <param name="h">需要等待的核心对象句柄</param>
			/// <param name="main_wnd">主窗口,用于执行期间屏蔽消息输入</param>
			void no_blocking_wait_for_handle(System::IntPtr h, System::IntPtr main_wnd)
			{
				techlego::am::idle_handling* pin = new techlego::am::idle_handling();
				pin->no_blocking_wait_for_handle(HANDLE(h.ToPointer()), HWND(main_wnd.ToPointer()));

				delete pin;
			}
		};


		public value struct global abstract
		{
			/// <summary>
			/// 有序点云计算法向
			/// </summary>
			/// <param name="pts">有序点云，作为输入与输出</param>
			/// <param name="width">像素宽</param>
			/// <param name="height">像素高</param>
			static void compute_ordered_point_cloud_normal(array<valid_pos_normal^>^ pts, int width, int height)
			{
				techlego::valid_pos_normal* arr1 = new techlego::valid_pos_normal[pts->Length];
				for (int i = 0; i < pts->Length; i++)
				{
					arr1[i] = *pts[i]->m_p;
				}
				techlego::am::compute_ordered_point_cloud_normal(&arr1[0], width, height);
				for (int i = 0; i < pts->Length; i++)
				{
					 *pts[i]->m_p = arr1[i];
				}
				delete[]arr1;
			}

			/// <summary>
			/// 是否激活内存泄漏信息输出,默认是激活状态,只针对DEBUG版有效,RELEASE版提供了该函数,但不起任何作用
			/// 调试的过程中,如果显示内存泄漏信息,大多数是调用的问题
			/// </summary>
			/// <param name="enabled">是否激活内存泄漏信息输出</param>
			static void enable_memory_leak_report(bool enabled)
			{
				techlego::am::enable_memory_leak_report(enabled);
			}

			/// <summary>
			/// 是否激活内存泄漏追踪,默认是激活状态,只针对DEBUG版有效,RELEASE版提供了该函数,但不起任何作用
			/// 如果为非激活状态,往下的内存分配动作不会被追踪记录
			/// </summary>
			/// <param name="enabled">是否激活内存泄漏追踪</param>
			static void enable_memory_leak_trace(bool enabled)
			{
				techlego::am::enable_memory_leak_trace(enabled);
			}
			/// <summary>
			/// 当核心对象句柄处于有信号状态时返回,常用于直接等待会永久阻塞的情形
			/// </summary>
			/// <param name="h">核心对象句柄</param>
			static void no_blocking_wait_for_handle(System::IntPtr  h)
			{
				techlego::am::no_blocking_wait_for_handle(HANDLE(h.ToPointer()));
			}

			/// <summary>
			/// 创建techlego的服务进程,该函数返回的时候,服务已经正常运行.如果永远不返回,请升级techlego到最新旗舰版本
			/// </summary>
			/// <param name="full_path">可执行文件的完整路径</param>
			/// <param name="nCmdShow">主窗口的显示方式,含义等同于ShowWindow的最后一个参数</param>
			/// <returns>进程创建的结果</returns>
			static create_process_result create_techlego_process2(System::String^ full_path, WSS nCmdShow)
			{
				pin_ptr<const wchar_t> str_full_path = PtrToStringChars(full_path);
				return (create_process_result)techlego::am::create_techlego_process2(str_full_path, (int)nCmdShow);
			}
			static create_process_result create_techlego_process2(System::String^ full_path)
			{
				return global::create_techlego_process2(full_path, WSS::HIDE);
			}

			/// <summary>
			/// 得到旋转矩阵和平移向量m,t, 使得pst1=m*pst2+t最接近
			/// </summary>
			/// <param name="pts1">输入，坐标系1下的点坐标</param>
			/// <param name="pts2">输入，坐标系2下的点坐标</param>
			/// <param name="total">输入，配对点的数量</param>
			/// <param name="m">输出，旋转矩阵</param>
			/// <param name="t">输出，平移向量</param>
			/// <returns>返回: 变换后,各个点对距离的平方和</returns>
			static double get_rt_by_pt_pairs(array<pos3f>^ pts1, array<pos3f>^ pts2, int total, array<double, 2>^ m, array<double>^ t)
			{
				if (m->GetLength(0) < 3 || m->GetLength(1) < 3 || t->Length<3)
					throw;

				techlego::pos3f* a = new techlego::pos3f[pts1->Length];
				techlego::pos3f* b = new techlego::pos3f[pts1->Length];
				for (size_t i = 0; i < pts1->Length; i++)
				{
					a[i] = { pts1[i].m_x, pts1[i].m_y, pts1[i].m_z };
				}
				for (size_t i = 0; i < pts1->Length; i++)
				{
					b[i] = { pts2[i].m_x, pts2[i].m_y, pts2[i].m_z };
				}
				double mm[3][3];
				for (size_t i = 0; i < m->GetLength(0); i++)
				{
					for (size_t j = 0; j < m->GetLength(1); j++)
					{
						mm[i][j] = m[i, j];
					}
				}
				double tt[3];
				for (size_t i = 0; i < t->Length; i++)
				{
					tt[i] = t[i];
				}
				auto ret = techlego::am::get_rt_by_pt_pairs(a, b, total, mm, tt);
				for (size_t i = 0; i < m->GetLength(0); i++)
				{
					for (size_t j = 0; j < m->GetLength(1); j++)
					{
						m[i, j] = mm[i][j];
					}
				}
				for (size_t i = 0; i < t->Length; i++)
				{
					t[i] = tt[i];
				}
				return ret;
			}


			/// <summary>
			/// 如果pose1到pose2只有转动没有平动,该函数将求出pose1到pose2的转轴信息
			/// </summary>
			/// <param name="pose1">世界坐标系下的坐标=pose1.m_r*转盘坐标系下的坐标+pose1.m_t</param>
			/// <param name="pose2">世界坐标系下的坐标=pose2.m_r*转盘坐标系下的坐标+pose2.m_t</param>
			/// <param name="n_pt">前三个是世界坐标系下的转轴旋转向量,后三个是世界坐标系下转轴上的点坐标</param>
			static void get_rotate_vector_and_axis_pt(pose_3d^ pose1, pose_3d^ pose2, array<double>^ n_pt)
			{
				if (n_pt->Length < 6)
					throw;
				pin_ptr<double> ptr = &n_pt[0];
				double* p = ptr;
				techlego::am::get_rotate_vector_and_axis_pt(*pose1->m_p, *pose2->m_p, {p, sizeof(double), 6});
			}

		};
	}
	
	public value struct h_base_object
	{
		techlego::h_base_object* m_p;

		/// <summary>
		/// 得到对象的名称
		/// </summary>
		/// <returns>对象名称</returns>
		System::String^ get_name()
		{
			wchar_t* wstr = m_p->get_name();
			System::String^ str = gcnew System::String(wstr);
			return str;
		}

		/// <summary>
		/// 设置对象的名称,用于标识,避免混乱和辅助调试
		/// </summary>
		/// <param name="name">对象名称</param>
		void set_name(System::String^ name)
		{
			pin_ptr<const wchar_t> str = PtrToStringChars(name);
			m_p->set_name(str);
		}

		/// <summary>
		/// 类型转换为h_coordinate*,相当于dynamic_cast到继承类
		/// </summary>
		/// <returns>可能为nullptr</returns>
		//h_coordinate dynamic_cast_to_h_coordinate()
		//{
		//	//auto au = gcnew h_coordinate();
		//	h_coordinate au;
		//	au.m_p = m_p->dynamic_cast_to_h_coordinate();
		//	return au;
		//}

		/// <summary>
		/// 类型转换为h_pt_cloud*,相当于dynamic_cast到继承类
		/// </summary>
		/// <returns>可能为nullptr</returns>
		//h_pt_cloud^ dynamic_cast_to_h_pt_cloud()
		//{
		//	auto ui = gcnew h_pt_cloud;
		//	ui->m_p = m_p->dynamic_cast_to_h_pt_cloud();
		//	return ui;
		//}

	};

	public value struct h_coordinate
	{
		techlego::h_coordinate* m_p;

		unique_coordinate^ make_unique()
		{
			auto ret = techlego::h_coordinate::make_unique();
			auto ui = gcnew unique_coordinate;
			ui->m_p = ret.release();
			return ui;
		}

		shared_coordinate^ make_shared()
		{
			auto ui = gcnew shared_coordinate;
			*ui->m_p = techlego::h_coordinate::make_shared();
			return ui;
		}

		/// <summary>
		/// 等于操作符重载,用于备份
		/// </summary>
		/// <param name="coor">需要复制的坐标系</param>
		/// <returns>当前对象的引用,支持连续=</returns>
		h_coordinate copy(h_coordinate coor)
		{
			h_coordinate ui;
			ui.m_p = &m_p->operator=(*coor.m_p);
			return ui;
		}

		/// <summary>
		/// 得到坐标系位姿
		/// </summary>
		/// <returns>坐标系位姿</returns>
		pose_3d_view get_pose()
		{
			return { &m_p->get_pose() };
		}

		/// <summary>
		/// 得到移动位姿,使得当前坐标系(this)与dest目标坐标系重合
		/// </summary>
		/// <param name="dest">目标坐标系</param>
		/// <param name="moving_pose">返回移动位姿</param>
		void compute_moving_pose(h_coordinate dest, pose_3d^ moving_pose)
		{
			m_p->compute_moving_pose(dest.m_p, *moving_pose->m_p);
		}

		/// <summary>
		/// 类型转换为h_base_object*,相当于转换到基类
		/// </summary>
		/// <returns>h_base_object指针</returns>
		shared_base_object^ cast_to_h_base_object(shared_coordinate_view mp)
		{
			shared_base_object^ ui = gcnew shared_base_object;
			std::shared_ptr<techlego::h_base_object> p(*mp.m_p, m_p->cast_to_h_base_object());
			*ui->m_p = p;
			return ui;
		}
	};

	public ref struct vector_h_coordinate
	{
		bin::vector_h<techlego::h_coordinate>* m_p = new bin::vector_h<techlego::h_coordinate>;

		~vector_h_coordinate()
		{
			delete m_p; m_p = nullptr;
		}

		!vector_h_coordinate()
		{
			delete m_p; m_p = nullptr;
		}

		h_coordinate get_by_index(size_t index)
		{
			return { &(*m_p)[index] };
		}

		size_t get_size()
		{
			return { (*m_p).m_size };
		}

		void resize(size_t size)
		{
			(*m_p).resize(size);
		}

		void emplace_back(techlego_cs::h_coordinate p)
		{
			(*m_p).emplace_back(*p.m_p);
		}
	};


	public value struct h_pt_cloud
	{
		techlego::h_pt_cloud* m_p;

		unique_pt_cloud^ make_unique()
		{
			auto ret = techlego::h_pt_cloud::make_unique();
			auto ui = gcnew unique_pt_cloud;
			ui->m_p = ret.release();
			return ui;
		}

		shared_pt_cloud^ make_shared()
		{
			auto ui = gcnew shared_pt_cloud;
			*ui->m_p = techlego::h_pt_cloud::make_shared();
			return ui;
		}

		/// <summary>
		/// 等于操作符重载,用于备份
		/// </summary>
		/// <param name="pts">需要复制的点云</param>
		/// <returns>当前对象的引用,支持连续=</returns>
		h_pt_cloud copy(h_pt_cloud pts)
		{
			h_pt_cloud ui;
			ui.m_p = &m_p->operator=(*pts.m_p);
			return ui;
		}

		/// <summary>
		/// 得到点云
		/// </summary>
		/// <returns>点云</returns>
		vector_pos6f^ get_pts()
		{
			auto vec = gcnew vector_pos6f;
			*vec->m_native_vector = m_p->get_pts();
			return vec;
		}

		/// <summary>
		/// 类型转换为h_base_object*,相当于转换到基类
		/// </summary>
		/// <returns>h_base_object指针</returns>
		shared_base_object^ cast_to_h_base_object(shared_coordinate_view^ mp)
		{
			shared_base_object^ ui = gcnew shared_base_object;
			std::shared_ptr<techlego::h_base_object> p(*mp->m_p, m_p->cast_to_h_base_object());
			*ui->m_p = p;
			return ui;
		}
	};

	public value struct h_binding_objects
	{
		techlego::h_binding_objects* m_p;

		static unique_binding_objects^ make_unique()
		{
			auto ret = techlego::h_binding_objects::make_unique();
			auto ui = gcnew unique_binding_objects;
			ui->m_p = ret.release();
			return ui;
		}

		static shared_binding_objects^ make_shared()
		{
			auto ui = gcnew shared_binding_objects;
			*ui->m_p = techlego::h_binding_objects::make_shared();
			return ui;
		}

		/// <summary>
		/// 得到绑定的对象集合
		/// </summary>
		/// <returns>绑定的对象集合</returns>
		vector_shared_base_object_view get_objects()
		{
			return { &m_p->get_objects() };
		}

		/// <summary>
		/// 把绑定的所有对象以位置相对不变的方式通过移动位姿(旋转平移)进行移动,绑定的所有对象都会做相应的改动
		/// </summary>
		/// <param name="pose">移动位姿</param>
		void move_to(pose_3d^ pose)
		{
			m_p->move_to(*pose->m_p);
		}
	};

	public value struct depth_mapping_view
	{
		techlego::depth_mapping* m_p;

		/// <summary>
		/// 获取3D坐标基准值
		/// </summary>
		/// <param name="m_base_x">x</param>
		/// <param name="m_base_y">y</param>
		/// <param name="m_base_z">z</param>
		void get_base_3d(double% m_base_x, double% m_base_y, double% m_base_z)
		{
			m_base_x = m_p->m_base_x;
			m_base_y = m_p->m_base_y;
			m_base_z = m_p->m_base_z;
		}

		/// <summary>
		/// 获取每个深度像素的比例尺
		/// </summary>
		/// <param name="m_scale_x">x</param>
		/// <param name="m_scale_y">y</param>
		/// <param name="m_scale_z">z</param>
		void get_scale_3d(double% m_scale_x, double% m_scale_y, double% m_scale_z)
		{
			m_scale_x = m_p->m_scale_x;
			m_scale_y = m_p->m_scale_y;
			m_scale_z = m_p->m_scale_z;
		}
		/// <summary>
		/// 获取所有映射像素
		/// </summary>
		/// <returns>所有的映射像素</returns>
		array<unsigned short>^ get_pixels()
		{
			array<unsigned short>^ ret = gcnew array<unsigned short>(m_p->m_pixels.m_size);
			for (size_t i = 0; i < m_p->m_pixels.m_size; i++)
			{
				ret[i] = m_p->m_pixels[i];
			}
			return ret;
		}
	};

	public ref struct depth_mapping
	{
		techlego::depth_mapping* m_p = new techlego::depth_mapping();
		~depth_mapping()
		{
			delete m_p; m_p = nullptr;
		}
		!depth_mapping()
		{
			delete m_p; m_p = nullptr;
		}
		depth_mapping_view get_view()
		{
			return { m_p };
		}
	};

	public value struct depth_mapping_input_view
	{
		techlego::depth_mapping_input* m_p;

		/// <summary>
		/// 获取3D坐标的补偿值，需要为正,这会影响到depth_mapping的m_base_x, m_base_y, m_base_z成员的计算结果,数值越大,输出的计算结果越小
		/// </summary>
		/// <param name="m_offset_x">3D坐标x的补偿值</param>
		/// <param name="m_offset_y">3D坐标y的补偿值</param>
		/// <param name="m_offset_z">3D坐标z的补偿值</param>
		void get_offset_3d(double% m_offset_x, double% m_offset_y, double% m_offset_z)
		{
			m_offset_x = m_p->m_offset_x;
			m_offset_y = m_p->m_offset_y;
			m_offset_z = m_p->m_offset_z;
		}


		/// <summary>
		/// 映射点云,作为深度图.针对一个像素的整数坐标(nx,ny,nz),针对nz为有效映射数据时,还原的3D坐标为
		/// x=(nx-m_mapping_x[0])*dm.m_scale_x+dm.m_base_x
		/// y=(ny-m_mapping_y[0])*dm.m_scale_y+dm.m_base_y
		/// z=(nz-m_mapping_z[0])*dm.m_scale_z+dm.m_base_z
		/// </summary>
		/// <param name="points">输入点云</param>
		/// <param name="dm">输出深度映射</param>
		/// <returns>是否成功</returns>
		bool mapping(array<pos3f>^ points, depth_mapping^ dm)
		{
			size_t len = points->Length;
			techlego::pos3f* arr = new techlego::pos3f[len];
			for (size_t i = 0; i < len; i++)
			{
				arr[i].m_x = points[i].m_x;
				arr[i].m_y = points[i].m_y;
				arr[i].m_z = points[i].m_z;
			}
			return m_p->mapping({ &arr[0],sizeof(techlego::pos3f),len }, *dm->m_p);
		}

		/// <summary>
		/// 以插值填充的方式映射点云,作为深度图.针对一个像素的整数坐标(nx,ny,nz),针对nz为有效映射数据时,还原的3D坐标为
		/// x=(nx-m_mapping_x[0])*dm.m_scale_x+dm.m_base_x
		/// y=(ny-m_mapping_y[0])*dm.m_scale_y+dm.m_base_y
		/// z=(nz-m_mapping_z[0])*dm.m_scale_z+dm.m_base_z
		/// </summary>
		/// <param name="points">输入点云</param>
		/// <param name="dm">输出深度映射</param>
		/// <param name="radius">填充半径</param>
		/// <param name="bounding">是否需要点在包围状态下,才进行填充</param>
		/// <returns>是否成功</returns>
		bool mapping(array<pos3f>^ points, depth_mapping^ dm, float radius, bool bounding)
		{
			size_t len = points->Length;
			techlego::pos3f* arr = new techlego::pos3f[len];
			for (size_t i = 0; i < len; i++)
			{
				arr[i].m_x = points[i].m_x;
				arr[i].m_y = points[i].m_y;
				arr[i].m_z = points[i].m_z;
			}
			return m_p->mapping({ &arr[0],sizeof(techlego::pos3f),len }, *dm->m_p, radius, bounding);
		}

	};

	public ref struct depth_mapping_input
	{
		techlego::depth_mapping_input* m_p = new techlego::depth_mapping_input();
		~depth_mapping_input()
		{
			delete m_p; m_p = nullptr;
		}
		!depth_mapping_input()
		{
			delete m_p; m_p = nullptr;
		}
		depth_mapping_input_view get_view()
		{
			return { m_p };
		}
	};

	public value struct h_tree_3f
	{
		techlego::h_tree_3f* m_p;

		/// <summary>
		/// 通过unique_ptr创建对象
		/// </summary>
		/// <param name="pts">坐标点</param>
		/// <returns>返回对象</returns>
		static unique_tree_3f^ make_unique(array<pos3f>^ pts)
		{
			size_t len = pts->Length;
			techlego::pos3f* arr = new techlego::pos3f[len];
			for (size_t i = 0; i < len; i++)
			{
				arr[i].m_x = pts[i].m_x;
				arr[i].m_y = pts[i].m_y;
				arr[i].m_z = pts[i].m_z;
			}
			auto ret = techlego::h_tree_3f::make_unique({ &arr[0],sizeof(techlego::pos3f),len });
			auto ui = gcnew unique_tree_3f;
			ui->m_p = ret.release();
			return ui;
		}

		/// <summary>
		/// 通过shared_ptr创建对象
		/// </summary>
		/// <param name="pts">坐标点</param>
		/// <returns>返回对象</returns>
		static shared_tree_3f^ make_shared(array<pos3f>^ pts)
		{
			size_t len = pts->Length;
			techlego::pos3f* arr = new techlego::pos3f[len];
			for (size_t i = 0; i < len; i++)
			{
				arr[i].m_x = pts[i].m_x;
				arr[i].m_y = pts[i].m_y;
				arr[i].m_z = pts[i].m_z;
			}
			auto ui = gcnew shared_tree_3f;
			*ui->m_p = techlego::h_tree_3f::make_shared({ &arr[0],sizeof(techlego::pos3f),len });
			return ui;
		}

		/// <summary>
		/// 通过shared_ptr创建对象
		/// </summary>
		/// <param name="pts">坐标点</param>
		/// <returns>返回对象</returns>
		static shared_tree_3f^ make_shared(vector_pos6f^ pts)
		{
			size_t len = pts->size();
			techlego::pos3f* arr = new techlego::pos3f[len];
			for (size_t i = 0; i < len; i++)
			{
				arr[i].m_x = pts->get_by_index(i).m_x;
				arr[i].m_y = pts->get_by_index(i).m_y;
				arr[i].m_z = pts->get_by_index(i).m_z;
			}
			auto ui = gcnew shared_tree_3f;
			*ui->m_p = techlego::h_tree_3f::make_shared({ &arr[0],sizeof(techlego::pos3f),len });
			return ui;
		}
		/// <summary>
		/// 构建空间搜索树
		/// </summary>
		/// <returns>是否成功,如果点数为0,返回失败</returns>
		bool build_tree()
		{
			return m_p->build_tree();
		}
		/// <summary>
		/// k近邻搜索
		/// </summary>
		/// <param name="query_pt">查询点</param>
		/// <param name="k">查询最近的k个点,当k是0的时候,返回空</param>
		/// <returns>最近的点序号</returns>
		vector_size_t^ knn_search(pos3f query_pt, int k)
		{
			vector_size_t^ ret = gcnew vector_size_t;
			techlego::pos3f* t = new techlego::pos3f();
			t->m_x = query_pt.m_x;
			t->m_y = query_pt.m_y;
			t->m_z = query_pt.m_z;

			*ret->m_native_vector = std::move(m_p->knn_search(*t, k));
			return ret;
		}

		/// <summary>
		/// 基于半径的搜索
		/// </summary>
		/// <param name="query_pt">查询点</param>
		/// <param name="k">查询半径内最近的k个点,如果为-1,代表查询所有</param>
		/// <param name="radius">半径</param>
		/// <param name="sorted">返回的序号是否基于距离由小到大排序</param>
		/// <returns>点的序号</returns>
		vector_size_t^ radius_search(pos3f query_pt, int k, float radius, bool sorted)
		{
			vector_size_t^ ret = gcnew vector_size_t;
			techlego::pos3f* t = new techlego::pos3f();
			t->m_x = query_pt.m_x;
			t->m_y = query_pt.m_y;
			t->m_z = query_pt.m_z;
			*ret->m_native_vector = std::move(m_p->radius_search(*t, k, radius, sorted));
			return ret;
		}

		/// <summary>
		/// 基于半径的搜索
		/// </summary>
		/// <param name="query_pt">查询点</param>
		/// <param name="k">查询半径内最近的k个点,如果为-1,代表查询所有</param>
		/// <param name="radius">半径</param>
		/// <param name="sorted">返回的序号是否基于距离由小到大排序</param>
		/// <returns>点的序号</returns>
		vector_size_t^ radius_search(pos6f query_pt, int k, float radius, bool sorted)
		{
			vector_size_t^ ret = gcnew vector_size_t;
			techlego::pos3f* t = new techlego::pos3f();
			t->m_x = query_pt.m_x;
			t->m_y = query_pt.m_y;
			t->m_z = query_pt.m_z;
			*ret->m_native_vector = std::move(m_p->radius_search(*t, k, radius, sorted));
			return ret;
		}

	};

	public value struct global abstract
	{
		/// <summary>
		/// 创建通讯
		/// </summary>
		/// <param name="ip">服务端IP</param>
		/// <param name="port">服务端端口</param>
		/// <returns>返回有效指针代表通讯成功</returns>
		static shared_binary_protocol^ create_binary_protocol(System::String^ ip, int port)
		{
			auto ret = gcnew shared_binary_protocol;

			pin_ptr<const wchar_t> str_ip = PtrToStringChars(ip);
			*ret->m_p = techlego::create_binary_protocol(str_ip, port);
			return ret;
		}

		/// <summary>
		/// 从文件中得到对称轴,文件格式为x y z nx ny nz
		/// </summary>
		/// <param name="file_name">文件名</param>
		/// <param name="pos">输出对称轴</param>
		/// <returns>是否成功</returns>
		static bool create_symmetry_axis_from_file(System::String^ file_name, pos6d^ pos)
		{
			pin_ptr<const wchar_t> strfile = PtrToStringChars(file_name);
			return techlego::create_symmetry_axis_from_file(strfile, *pos->m_p);
		}

		/// <summary>
		/// 针对具有轴对称的物体,找到等价的旋转平移,保证移动后的旋转轴不发生变化,并且移动的角度最小
		/// </summary>
		/// <param name="axis1">移动前的旋转轴</param>
		/// <param name="pose1">旋转平移</param>
		/// <param name="axis2">输出移动后的旋转轴</param>
		/// <param name="pose2">输出等价旋转平移</param>
		static void equivalent_pose_by_axis(pos6d^ axis1, pose_3d^ pose1, pos6d^ axis2, pose_3d^ pose2)
		{
			techlego::equivalent_pose_by_axis(*axis1->m_p, *pose1->m_p, *axis2->m_p, *pose2->m_p);
		}

		/// <summary>
		/// 针对具有轴对称的物体,找到等价的指定数量的旋转平移,保证移动后的旋转轴不发生变化
		/// </summary>
		/// <param name="axis1">移动前的旋转轴</param>
		/// <param name="pose1">旋转平移</param>
		/// <param name="test_pt">测试点坐标,供以后筛选最优使用,可以为nullptr</param>
		/// <param name="axis2">输出移动后的旋转轴</param>
		/// <param name="poses">输出等价旋转平移,如果test_pt不为nullptr,会输出变换后的坐标给pose_3d_with_pt::m_pt,数组的数量相当于360°均分的份数</param>
		static void equivalent_pose_by_axis(pos6d^ axis1, pose_3d^ pose1, pos3d^ test_pt, pos6d^ axis2, array<pose_3d_with_pt^>^ poses)
		{
			size_t len = poses->Length;
			techlego::pose_3d_with_pt* arrptr = new techlego::pose_3d_with_pt[len];
			techlego::equivalent_pose_by_axis(*axis1->m_p, *pose1->m_p, test_pt->m_p, *axis2->m_p, { &arrptr[0], sizeof(techlego::pose_3d_with_pt), len});
			for (int i = 0; i < len; i++)
			{
				*poses[i]->m_p = arrptr[i];
			}
		}

		/// <summary>
		/// 针对具有轴对称的物体,并且基于旋转轴指定的点,同时具备180°旋转对称,找到等价的旋转平移,保证移动后的旋转轴不发生变化,并且移动的角度最小
		/// </summary>
		/// <param name="axis1">移动前的旋转轴,前三个坐标位于轴上,同时也是180°对称点</param>
		/// <param name="pose1">旋转平移</param>
		/// <param name="axis2">输出移动后的旋转轴</param>
		/// <param name="pose2">输出等价旋转平移</param>
		static void equivalent_pose_by_axis2(pos6d^ axis1, pose_3d^ pose1, pos6d^ axis2, pose_3d^ pose2)
		{
			techlego::equivalent_pose_by_axis2(*axis1->m_p, *pose1->m_p, *axis2->m_p, *pose2->m_p);
		}

		/// <summary>
		/// 针对具有中心点对称的物体(例如球体),找到等价的旋转平移,保证移动后的中心点不发生变化,并且只做平动,不做转动
		/// </summary>
		/// <param name="center1">移动前的中心</param>
		/// <param name="pose1">旋转平移</param>
		/// <param name="center2">输出移动后的中心</param>
		/// <param name="pose2">输出等价旋转平移</param>
		static void equivalent_pose_by_center(pos3d^ center1, pose_3d^ pose1, pos3d^ center2, pose_3d^ pose2)
		{
			techlego::equivalent_pose_by_center(*center1->m_p, *pose1->m_p, *center2->m_p, *pose2->m_p);
		}


		/// <summary>
		/// 从文件中创建坐标系对象集合,文件中的每一行代表xyz+四元数
		/// </summary>
		/// <param name="file_name">文件名</param>
		/// <returns>坐标系对象集合</returns>
		static vector_shared_coordinate^ create_coordinates_from_file(System::String^ file_name)
		{
			pin_ptr<const wchar_t> str = PtrToStringChars(file_name);
			vector_shared_coordinate^ r = gcnew vector_shared_coordinate;
			*r->m_native_vector = std::move(techlego::create_coordinates_from_file(str));
			return r;
		}

		/// <summary>
		/// 计算点云边界
		/// </summary>
		/// <param name="input">输入点云</param>
		/// <param name="radius_search">计算半径,如果该值为0,需要指定k_search</param>
		/// <param name="k_search">采用近邻搜索数量.如果没有给定计算半径,需要设定为不为0的数值</param>
		/// <param name="angle_threshold">参与计算的最大角度,弧度为单位,默认填1.57079632679489661923</param>
		/// <returns>位于边界的点云序号</returns>
		static vector_unsigned_int^ calculate_boundary(array<pos6f>^ input, double radius_search, int k_search , float angle_threshold )
		{
			size_t len = input->Length;
			techlego::pos6f* arrptr = new techlego::pos6f[len];
			for (size_t i = 0; i < len; i++)
			{
				arrptr[i].m_x = input[i].m_x;
				arrptr[i].m_y = input[i].m_y;
				arrptr[i].m_z = input[i].m_z;
				arrptr[i].m_nx = input[i].m_nx;
				arrptr[i].m_ny = input[i].m_ny;
				arrptr[i].m_nz = input[i].m_nz;
			}
			vector_unsigned_int^ ret = gcnew vector_unsigned_int;
			*ret->m_native_vector = techlego::calculate_boundary({ &arrptr[0], sizeof(techlego::pos6f), len }, radius_search, k_search, angle_threshold);
			return ret;
		}

		/// <summary>
		/// 计算点云边界
		/// </summary>
		/// <param name="input">输入点云</param>
		/// <param name="radius_search">计算半径,如果该值为0,需要指定k_search</param>
		/// <param name="k_search">采用近邻搜索数量.如果没有给定计算半径,需要设定为不为0的数值</param>
		/// <param name="angle_threshold">参与计算的最大角度,弧度为单位,默认填1.57079632679489661923</param>
		/// <returns>位于边界的点云序号</returns>
		static vector_unsigned_int^ calculate_boundary(vector_pos6f^ input, double radius_search, int k_search, float angle_threshold)
		{
			size_t len = input->size();
			techlego::pos6f* arrptr = new techlego::pos6f[len];
			for (size_t i = 0; i < len; i++)
			{
				arrptr[i].m_x = input->get_by_index(i).m_x;
				arrptr[i].m_y = input->get_by_index(i).m_y;
				arrptr[i].m_z = input->get_by_index(i).m_z;
				arrptr[i].m_nx = input->get_by_index(i).m_nx;
				arrptr[i].m_ny = input->get_by_index(i).m_ny;
				arrptr[i].m_nz = input->get_by_index(i).m_nz;
			}
			vector_unsigned_int^ ret = gcnew vector_unsigned_int;
			*ret->m_native_vector = techlego::calculate_boundary({ &arrptr[0], sizeof(techlego::pos6f), len }, radius_search, k_search, angle_threshold);
			return ret;
		}

		/// <summary>
		/// 计算点云曲率
		/// </summary>
		/// <param name="input">输入点云</param>
		/// <param name="radius_search">计算半径,如果该值为0,需要指定k_search</param>
		/// <param name="k_search">采用近邻搜索数量.如果没有给定计算半径,需要设定为不为0的数值</param>
		/// <returns>每个点的曲率,注意,允许负曲率出现</returns>
		static vector_float^ calculate_curvature(array<pos6f>^ input, double radius_search, int k_search)
		{
			size_t len = input->Length;
			techlego::pos6f* arrptr = new techlego::pos6f[len];
			for (size_t i = 0; i < len; i++)
			{
				arrptr[i].m_x = input[i].m_x;
				arrptr[i].m_y = input[i].m_y;
				arrptr[i].m_z = input[i].m_z;
				arrptr[i].m_nx = input[i].m_nx;
				arrptr[i].m_ny = input[i].m_ny;
				arrptr[i].m_nz = input[i].m_nz;
			}
			vector_float^ ret = gcnew vector_float;
			*ret->m_native_vector = techlego::calculate_curvature({ &arrptr[0], sizeof(techlego::pos6f), len }, radius_search, k_search);
			return ret;
		}

		/// <summary>
		/// 从文件中读取点云,支持asc,ply,stl,obj,dxf,3ds,ive,osg格式
		/// 如果是点云格式,需要点云具有法向信息;如果是网格格式,会优先使用点云法向,如果不存在点云法向,会通过网格计算法向
		/// </summary>
		/// <param name="full_name">包含路径的文件名称</param>
		/// <param name="cloud">输出点云</param>
		/// <returns>如果成功,返回nullptr,否则返回错误信息</returns>
		static System::String^ read_file(System::String^ full_name, vector_pos6f^ cloud)
		{
			pin_ptr<const wchar_t> wstr = PtrToStringChars(full_name);
			const char* str = techlego::read_file(wstr, *cloud->m_native_vector);
			System::String^ ret = gcnew System::String(str);
			return ret;
		}

		/// <summary>
		/// 点云写入文件,支持asc,ply.点的顺序可能会发生改变
		/// </summary>
		/// <param name="full_name">包含路径的文件名称</param>
		/// <param name="cloud">输入点云</param>
		/// <returns>如果成功,返回nullptr,否则返回错误信息</returns>
		static System::String^ write_file(System::String^ full_name, vector_pos6f^ cloud)
		{
			pin_ptr<const wchar_t> wstr = PtrToStringChars(full_name);
			const char* str = techlego::write_file(wstr, bin::h_span<const techlego::pos6f>(*cloud->m_native_vector));
			System::String^ ret = gcnew System::String(str);
			return ret;

		}

	};
}
