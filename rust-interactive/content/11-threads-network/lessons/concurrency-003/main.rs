use std::thread;
struct Cleanup;
impl Drop for Cleanup{fn drop(&mut self){println!("cleanup_panicking={}",thread::panicking());}}
fn main(){
    let handle=thread::spawn(||->Result<i32,&'static str>{let _cleanup=Cleanup;Err("输入无效")});
    match handle.join(){Ok(Ok(value))=>println!("成功 {value}"),Ok(Err(reason))=>println!("业务错误 {reason}"),Err(_)=>println!("线程panic")}
}
