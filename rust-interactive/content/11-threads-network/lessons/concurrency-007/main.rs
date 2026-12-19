use std::thread;
fn main() {
    let handle = thread::Builder::new().name("worker".into())
        .spawn(|| thread::current().name().unwrap().to_owned())
        .expect("线程创建失败");
    let name = handle.join().expect("线程执行失败");
    println!("名称 {name}");

    let plain = thread::spawn(|| thread::current().name().is_some());
    println!("默认有名称 {}", plain.join().expect("线程执行失败"));

}
