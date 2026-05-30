package com.lxyxlx.touchbot.adapter;

import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.ImageView;
import android.widget.TextView;

import com.lxyxlx.touchbot.R;
import com.lxyxlx.touchbot.ScriptBean;

import java.util.ArrayList;

import androidx.recyclerview.widget.RecyclerView;

public class ScriptListAdapter extends RecyclerView.Adapter<ScriptListAdapter.ViewHolder>{

    private ArrayList<ScriptBean> mData;

    public ScriptListAdapter(ArrayList<ScriptBean> data) {
        this.mData = data;
    }

    private ScriptBean selected = null;

    //全局的
    public static String selectedScript = "";


    private ScriptListAdapter.OnLongClickListener mLongClickListener;

    private OnMenuClickListener mMenuClickListener;


    public void setLongClickListener(ScriptListAdapter.OnLongClickListener longClickListener) {
        mLongClickListener = longClickListener;
    }

    public interface OnLongClickListener{
        boolean onLongClick(int position, String path);
    }

    public void setMenuClickListener(ScriptListAdapter.OnMenuClickListener menuClickListener) {
        mMenuClickListener = menuClickListener;
    }

    public interface OnMenuClickListener{
        void onMenuClick(String path, int height);
    }

    @Override
    public ViewHolder onCreateViewHolder(ViewGroup parent, int viewType) {
        // 实例化展示的view
        View v = LayoutInflater.from(parent.getContext()).inflate(R.layout.list_item_main, parent, false);
        // 实例化viewholder
        ViewHolder viewHolder = new ViewHolder(v);
        return viewHolder;
    }

    @Override
    public void onBindViewHolder(final ViewHolder holder, final int position) {
        // 绑定数据
        final ScriptBean scriptBean = mData.get(position);
        holder.tvName.setText(scriptBean.getName());
        //if (selected == scriptBean) {
        if(scriptBean.equals(selected)){
            holder.imgCheck.setSelected(true);
        } else {
            holder.imgCheck.setSelected(false);
        }
        holder.itemView.setOnClickListener(new View.OnClickListener(){

            @Override
            public void onClick(View v) {
                selected = scriptBean;
                selectedScript = scriptBean.getPath();
                notifyDataSetChanged();
            }
        });
        holder.itemView.setOnLongClickListener(new View.OnLongClickListener() {
            @Override
            public boolean onLongClick(View v) {
                return mLongClickListener.onLongClick(position, scriptBean.getPath());
            }
        });
        holder.imgMenu.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                int[] location = new int[2];
                holder.imgMenu.getLocationOnScreen(location);
                mMenuClickListener.onMenuClick(scriptBean.getPath(), location[1]);
            }
        });
    }

    @Override
    public int getItemCount() {
        return mData == null ? 0 : mData.size();
    }

    public static class ViewHolder extends RecyclerView.ViewHolder {

        TextView tvName;
        TextView tvDescription;
        ImageView imgCheck;
        ImageView imgMenu;

        public ViewHolder(View itemView) {
            super(itemView);
            tvName = (TextView) itemView.findViewById(R.id.tv_script_name);
            imgCheck = itemView.findViewById(R.id.img_script_select);
            imgMenu = itemView.findViewById(R.id.item_main_ig_dropdown);
        }
    }
}
