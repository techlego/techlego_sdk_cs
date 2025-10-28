#include "pch.h"
#include "techlego_sdk_cs.h"

#pragma comment(lib, "techlego_sdk.lib")
#pragma comment(lib, "HXComMemory.lib")

namespace techlego_cs
{
	h_scan3d_client unique_scan3d_client::get_h_scan3d_client()
	{
		return h_scan3d_client(m_p);
	}

	h_scan3d_client shared_scan3d_client::get_h_scan3d_client()
	{
		return h_scan3d_client(m_p->get());
	}

	h_image_info unique_image_info::get_h_image_info()
	{
		return {m_p};
	}
	
	h_image_info shared_image_info::get_h_image_info()
	{
		return { m_p->get() };
	}

	h_buffer unique_buffer::get_h_buffer()
	{
		return h_buffer(m_p);
	}

	h_buffer shared_buffer::get_h_buffer()
	{
		return h_buffer(m_p->get());
	}

	h_sensitivity_param unique_sensitivity_param::get_h_sensitivity_param()
	{
		return h_sensitivity_param(m_p);
	}

	h_sensitivity_param shared_sensitivity_param::get_h_sensitivity_param()
	{
		return h_sensitivity_param(m_p->get());
	}

	////add
	h_point_info unique_point_info::get_h_point_info()
	{
		return { m_p };
	}
	//add
	h_point_info shared_point_info::get_h_point_info()
	{
		return { m_p->get() };
	}
	//add
	h_remove_overlap unique_remove_overlap::get_h_remove_overlap()
	{
		return { m_p };
	}
	//add
	h_remove_overlap shared_remove_overlap::get_h_remove_overlap()
	{
		return { m_p->get() };
	}
	//add
	h_mesh unique_mesh::get_h_mesh()
	{
		return { m_p };
	}
	//add
	h_mesh shared_mesh::get_h_mesh()
	{
		return { m_p->get() };
	}
	//add
	h_feature_align_correct_parameters unique_feature_align_correct_parameters::get_h_feature_align_correct_parameters()
	{
		return { m_p };
	}
	//add
	h_feature_align_correct_parameters shared_feature_align_correct_parameters::get_h_feature_align_correct_parameters()
	{
		return { m_p->get() };
	}
	//add
	h_mark_info unique_mark_info::get_h_mark_info()
	{
		return { m_p };
	}
	//add
	h_mark_info shared_mark_info::get_h_mark_info()
	{
		return { m_p->get() };
	}
	//add
	h_collect_parameters unique_collect_parameters::get_h_collect_parameters()
	{
		return { m_p };
	}
	//add
	h_collect_parameters shared_collect_parameters::get_h_collect_parameters()
	{
		return { m_p->get() };
	}
	h_binding_objects unique_binding_objects::get_h_binding_objects()
	{
		return { m_p };
	}
	//add
	h_binding_objects shared_binding_objects::get_h_binding_objects()
	{
		return { m_p->get() };
	}


	//add
	h_coordinate unique_coordinate::get_h_coordinate()
	{
		return { m_p };
	}

	h_coordinate shared_coordinate_view::get_h_coordinate()
	{
		return { m_p->get() };
	}



	//add
	h_coordinate shared_coordinate::get_h_coordinate()
	{
		return { m_p->get() };
	}

	//add
	h_pt_cloud unique_pt_cloud::get_h_pt_cloud()
	{
		return { m_p };
	}
	//add
	h_pt_cloud shared_pt_cloud::get_h_pt_cloud()
	{
		return { m_p->get() };
	}

	//add
	h_tree_3f unique_tree_3f::get_h_tree_3f()
	{
		return { m_p };
	}
	//add
	h_tree_3f shared_tree_3f::get_h_tree_3f()
	{
		return { m_p->get() };
	}

	//add
	h_base_object shared_base_object::get_h_base_object()
	{
		return { m_p->get() };
	}

	namespace am
	{

	}
}
