package com.lxyxlx.touchbot.activity;

import android.content.Context;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;

import androidx.fragment.app.Fragment;
import androidx.recyclerview.widget.LinearLayoutManager;
import androidx.recyclerview.widget.RecyclerView;
import androidx.swiperefreshlayout.widget.SwipeRefreshLayout;

import android.util.Log;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.Toast;

import com.lxyxlx.touchbot.Config;
import com.lxyxlx.touchbot.RequestSocketImpl;
import com.lxyxlx.touchbot.widgets.CreateScriptDialog;
import com.lxyxlx.touchbot.FileUtil;
import com.lxyxlx.touchbot.widgets.RenameScriptDialog;
import com.lxyxlx.touchbot.ScriptBean;
import com.lxyxlx.touchbot.widgets.ScriptAddMenuDialog;
import com.lxyxlx.touchbot.R;
import com.lxyxlx.touchbot.adapter.ScriptListAdapter;
import com.lxyxlx.touchbot.widgets.ManageScriptDialog;
import com.lxyxlx.touchbot.widgets.ScriptItemMenuDialog;

import java.io.File;
import java.io.FilenameFilter;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * A simple {@link Fragment} subclass.
 * Activities that contain this fragment must implement the
 * {@link ScriptListFragment.OnFragmentInteractionListener} interface
 * to handle interaction events.
 * Use the {@link ScriptListFragment#newInstance} factory method to
 * create an instance of this fragment.
 */
//TODO 加载时间优化
public class ScriptListFragment extends Fragment implements View.OnClickListener {

    private static final String TAG = ScriptListFragment.class.getName();

    private OnFragmentInteractionListener mListener;

    private SwipeRefreshLayout srlScriptList;

    private RecyclerView rlvScriptList;

    private ScriptListAdapter scriptListAdapter;

    private ArrayList<ScriptBean> scriptList = new ArrayList<ScriptBean>();


    private LinearLayout llAddScript;

    //private GestureDetector mGestureDetector;


    public ScriptListFragment() {
        // Required empty public constructor
    }

    //这里暂时不要参数，所以为空
    public static ScriptListFragment newInstance() {
        ScriptListFragment fragment = new ScriptListFragment();
        return fragment;
    }

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
    }


//    //长按事件
//    private AdapterView.OnItemLongClickListener mOnItemLongClickListener = new AdapterView.OnItemLongClickListener() {
//
//        @Override
//        public boolean onItemLongClick(AdapterView<?> parent, View view, int position, long id) {
//            return false;
//        }
//    };
//
//    //单击事件
//    private AdapterView.OnItemClickListener mOnItemClickListener = new AdapterView.OnItemClickListener() {
//        @Override
//        public void onItemClick(AdapterView<?> parent, View view, int position, long id) {
//
//        }
//
//    };

    @Override
    public View onCreateView(LayoutInflater inflater, ViewGroup container,
                             Bundle savedInstanceState) {
        // Inflate the layout for this fragment
        View view = inflater.inflate(R.layout.fragment_scriptlist, container, false);

        srlScriptList = view.findViewById(R.id.layout_list);
        rlvScriptList = view.findViewById(R.id.rlv_script_list);
        llAddScript = view.findViewById(R.id.ll_add_script);

        scriptListAdapter = new ScriptListAdapter(scriptList);


        rlvScriptList.setAdapter(scriptListAdapter);
        rlvScriptList.setLayoutManager(new LinearLayoutManager(getActivity()));

//        mGestureDetector = new GestureDetector(this, new GestureDetector.SimpleOnGestureListener() {
//
//            //长按事件
//            @Override
//            public void onLongPress(MotionEvent e) {
//                super.onLongPress(e);
//                if (mOnItemLongClickListener != null) {
//                    View childView = rlvScriptList.findChildViewUnder(e.getX(), e.getY());
//                    if (childView != null) {
//                        int position = rlvScriptList.getChildLayoutPosition(childView);
//                        mOnItemLongClickListener.onItemLongClick(childView, position, id);
//                    }
//                }
//            }
//
//            //单击事件
//            @Override
//            public boolean onSingleTapUp(MotionEvent e) {
//                if (mOnItemClickListener != null) {
//                    View childView = rlvScriptList.findChildViewUnder(e.getX(), e.getY());
//                    if (childView != null) {
//                        int position = rlvScriptList.getChildLayoutPosition(childView);
//                        mOnItemClickListener.onItemClick(childView, position, id);
//                        return true;
//                    }
//                }
//
//                return super.onSingleTapUp(e);
//            }
//        });

        srlScriptList.setOnRefreshListener(new SwipeRefreshLayout.OnRefreshListener(){
            public void onRefresh() {
                initList();
                scriptListAdapter.notifyDataSetChanged();
                srlScriptList.setRefreshing(false);
            }
        });


        scriptListAdapter.setLongClickListener(itemLongListener);
        scriptListAdapter.setMenuClickListener(menuClickListener);
        llAddScript.setOnClickListener(this);

        return view;
    }

    private ScriptListAdapter.OnMenuClickListener menuClickListener = new ScriptListAdapter.OnMenuClickListener(){

        @Override
        public void onMenuClick(String path, int height) {

            final String finalPath = path;

            final ScriptItemMenuDialog scriptItemMenuDialog = new ScriptItemMenuDialog(getActivity(), height);
            //要先显示
            scriptItemMenuDialog.show();
            scriptItemMenuDialog.setRunClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    RequestSocketImpl.getInstance().startRun(finalPath);
                    scriptItemMenuDialog.dismiss();
                }
            });

        }
    };


    private ScriptListAdapter.OnLongClickListener itemLongListener = new ScriptListAdapter.OnLongClickListener() {
        @Override
        public boolean onLongClick(final int position, final String path) {

            final String fileName = path.substring(path.lastIndexOf("/")+1);
            final String parentPath = path.substring(0, path.lastIndexOf("/"));

            final ManageScriptDialog scriptLongClickDialog = new ManageScriptDialog(getActivity(), fileName);
            //要先显示
            scriptLongClickDialog.show();

            scriptLongClickDialog.setDeleteClickListener(new View.OnClickListener() {

                @Override
                public void onClick(View v) {
                    if(FileUtil.deleteFile(path)){
                        Toast.makeText(getActivity(), "删除成功", Toast.LENGTH_SHORT).show();
                        scriptList.remove(position);
                    }else{
                        Toast.makeText(getActivity(), "删除失败", Toast.LENGTH_SHORT).show();
                    }
                    scriptListAdapter.notifyDataSetChanged();
                    scriptLongClickDialog.dismiss();
                }
            });
            scriptLongClickDialog.setEditClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    scriptLongClickDialog.dismiss();
                    Intent intent = new Intent(getActivity(), EditScriptActivity.class);
                    intent.putExtra("path", path);
                    getActivity().startActivity(intent);
                }
            });
            scriptLongClickDialog.setRenameClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    scriptLongClickDialog.dismiss();

                    final RenameScriptDialog renameScriptDialog = new RenameScriptDialog(getActivity(), fileName);
                    //要先显示
                    renameScriptDialog.show();

                    renameScriptDialog.setConfirmClickListener(new View.OnClickListener() {

                        @Override
                        public void onClick(View v) {
                            String name = renameScriptDialog.getInputText();
                            if(!name.isEmpty()) {
                                String newPath = parentPath + "/" + name + ".lua";
                                if(FileUtil.renameFile(path, newPath)){
                                    initList();
                                    scriptListAdapter.notifyDataSetChanged();
                                    Toast.makeText(getActivity(), "修改成功", Toast.LENGTH_SHORT).show();
                                }else{
                                    Toast.makeText(getActivity(), "修改失败", Toast.LENGTH_SHORT).show();
                                }
                            }else{
                                Toast.makeText(getActivity(), "文件名不能为空", Toast.LENGTH_SHORT).show();
                            }
                            renameScriptDialog.dismiss();
                        }
                    });
                }
            });
            return true;
        }
    };

    //TODO 优化更新
    private void initList() {
        List<ScriptBean> list = UpdateData(FileUtil.LUA_DIR);
        if(list != null) {
            //scriptList.removeAll(list);
            scriptList.clear();
            scriptList.addAll(list);
        }
        Collections.sort(scriptList);
    }

    //TODO 优化
    public static List<ScriptBean> UpdateData(String path) {
        List<ScriptBean> s = new ArrayList<>();
        File file=new File(path);
        if (!file.exists()) {
            return null;
        }
        File[] files = file.listFiles(new FilenameFilter() {
            public boolean accept(File dir, String filename) {
                return filename.endsWith(".lua");
            }
        });
        if(files != null) {
            for (int i = 0; i < files.length; i++) {
                //TODO 目前没有描述
                s.add(new ScriptBean(files[i].getAbsolutePath(), "", files[i].lastModified()));
            }
        }
        return s;
    }

    // TODO: Rename method, update argument and hook method into UI event
    public void onButtonPressed(Uri uri) {
        if (mListener != null) {
            mListener.onFragmentInteraction(uri);
        }
    }

    @Override
    public void onAttach(Context context) {
        super.onAttach(context);
        if (context instanceof OnFragmentInteractionListener) {
            mListener = (OnFragmentInteractionListener) context;
        } else {
            throw new RuntimeException(context.toString()
                    + " must implement OnFragmentInteractionListener");
        }
    }

    @Override
    public void onDetach() {
        super.onDetach();
        mListener = null;
    }

    private final int CHOOSE_FILE_CODE = 0;

    @Override
    public void onClick(View v) {
        if(v == llAddScript) {
            final ScriptAddMenuDialog menuDialog = new ScriptAddMenuDialog(getActivity());
            //要先显示
            menuDialog.show();
            menuDialog.setImportClickListener(new View.OnClickListener() {

                @Override
                public void onClick(View v) {
                    menuDialog.dismiss();
                    Intent intent = new Intent(getActivity(), ImportFileActivity.class);
                    getActivity().startActivity(intent);
//                    Intent intent = new Intent(Intent.ACTION_GET_CONTENT);
//                    intent.setType("*/*").addCategory(Intent.CATEGORY_OPENABLE);
//                    try {
//                        startActivityForResult(Intent.createChooser(intent, "Choose File"), CHOOSE_FILE_CODE);
//                    } catch (ActivityNotFoundException e) {
//                        Toast.makeText(getActivity(), "未发现文件管理器", Toast.LENGTH_SHORT).show();
//                    }
                }
            });

            menuDialog.setNewClickListener(new View.OnClickListener() {

                @Override
                public void onClick(View v) {
                    menuDialog.dismiss();

                    final CreateScriptDialog scriptNewDialog = new CreateScriptDialog(getActivity());
                    //要先显示
                    scriptNewDialog.show();

                    scriptNewDialog.setConfirmClickListener(new View.OnClickListener() {

                        @Override
                        public void onClick(View v) {
                            scriptNewDialog.dismiss();
                            String name = scriptNewDialog.getInputText();
                            if(!name.isEmpty()){
                                name = name + ".lua";
                                String path = FileUtil.LUA_DIR + name;
                                if(FileUtil.hasPermission(getActivity())){
                                    Intent intent = new Intent(getActivity(), EditScriptActivity.class);
                                    intent.putExtra("path", path);
                                    getActivity().startActivity(intent);
                                }else {
                                    Toast.makeText(getActivity(), "没有SD卡读写权限", Toast.LENGTH_SHORT).show();
                                }
                            }else{
                                Toast.makeText(getActivity(), "请输入文件名", Toast.LENGTH_SHORT).show();
                            }
                        }
                    });

                }
            });

            menuDialog.setRecordClickListener(new View.OnClickListener() {

                @Override
                public void onClick(View v) {
                    menuDialog.dismiss();
                }
            });
        }
    }

    /**
     * This interface must be implemented by activities that contain this
     * fragment to allow an interaction in this fragment to be communicated
     * to the activity and potentially other fragments contained in that
     * activity.
     * <p>
     * See the Android Training lesson <a href=
     * "http://developer.android.com/training/basics/fragments/communicating.html"
     * >Communicating with Other Fragments</a> for more information.
     */
    public interface OnFragmentInteractionListener {
        // TODO: Update argument type and name
        void onFragmentInteraction(Uri uri);
    }

    @Override
    public void onResume() {
        super.onResume();
        initList();
        scriptListAdapter.notifyDataSetChanged();
    }
}
