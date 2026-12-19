async fn work() { println!("函数体"); }
fn main() {
    println!("创建前");
    let future = work();
    println!("创建后");
    drop(future);
    println!("丢弃后");
}
