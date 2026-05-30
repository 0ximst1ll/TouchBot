package com.lxyxlx.touchbot.adapter;

import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.ImageView;
import android.widget.TextView;

import com.lxyxlx.touchbot.R;

import java.util.ArrayList;
import java.util.List;

import androidx.annotation.NonNull;
import androidx.recyclerview.widget.RecyclerView;

public class ImportListAdapter extends RecyclerView.Adapter<RecyclerView.ViewHolder>{

    private ArrayList<String> mData;

    private ArrayList<Integer> selectedList = new ArrayList<Integer>();

    public ImportListAdapter(ArrayList<String> data) {
        this.mData = data;
    }

    public List<String> getSelectedList() {
        ArrayList<String> result = new ArrayList<>();
        for(int i : selectedList){
            result.add(mData.get(i));
        }
        return result;
    }

    @Override
    public RecyclerView.ViewHolder onCreateViewHolder(ViewGroup parent, int viewType) {
        // 实例化展示的view
        View v = LayoutInflater.from(parent.getContext()).inflate(R.layout.list_item_import, parent, false);
        // 实例化viewholder
        ImportListViewHolder viewHolder = new ImportListViewHolder(v);
        return viewHolder;
    }

    @Override
    public void onBindViewHolder(@NonNull RecyclerView.ViewHolder holder, final int position) {

        ImportListViewHolder myholder = (ImportListViewHolder)holder;
        String path = mData.get(position);
        myholder.tvName.setText(path.substring(path.lastIndexOf("/")+1));
        myholder.tvPath.setText(path);

        if(selectedList.contains(position)){
            myholder.imgSelected.setSelected(true);
        }else{
            myholder.imgSelected.setSelected(false);
        }

        holder.itemView.setOnClickListener(new View.OnClickListener(){

            @Override
            public void onClick(View v) {
                if(!selectedList.contains(position)){
                    selectedList.add((Integer)position);
                }else{
                    selectedList.remove((Integer) position);
                }
                notifyDataSetChanged();
            }
        });
    }

    @Override
    public int getItemCount() {
        return mData == null ? 0 : mData.size();
    }

    public static class ImportListViewHolder extends RecyclerView.ViewHolder {

        TextView tvName;
        TextView tvPath;
        ImageView imgSelected;

        public ImportListViewHolder(View itemView) {
            super(itemView);
            tvName = itemView.findViewById(R.id.tv_import_name);
            tvPath = itemView.findViewById(R.id.tv_script_path);
            imgSelected = itemView.findViewById(R.id.img_import_select);

        }
    }
}

