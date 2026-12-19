use std::{sync::OnceLock,panic::catch_unwind};
fn main(){
    let cell=OnceLock::new();
    let first_succeeds=false;
    let first=catch_unwind(||{cell.get_or_init(||{if first_succeeds{7}else{panic!("首次失败")}});});
    println!("首次成功 {}",first.is_ok());
    println!("未初始化 {}",cell.get().is_none());
    println!("最终 {}",cell.get_or_init(||8));
}
