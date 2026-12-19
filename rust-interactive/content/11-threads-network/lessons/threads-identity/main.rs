use std::thread;
fn main(){
    let start_named = || {
        thread::Builder::new()
            .name("checker".into())
            .spawn(|| thread::current().id())
            .expect("线程创建失败")
    };
    let left = start_named();
    let right = start_named();
    let left_id = left.thread().id();
    let right_id = right.thread().id();
    let left_result=left.join();let right_result=right.join();
    let left_reported=left_result.expect("left failed after both joins");let right_reported=right_result.expect("right failed after both joins");
    println!("句柄身份匹配 {}", left_id == left_reported && right_id == right_reported);
    println!("同名线程身份不同 {}", left_id != right_id);
}
