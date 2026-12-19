use std::thread;
fn main(){
    let count=2;
    let handles:Vec<_>=(1..=count).map(|n|thread::spawn(move||n*10)).collect();
    let results:Vec<_>=handles.into_iter().map(|handle|handle.join()).collect();
    let mut total=0;
    for result in results{total+=result.expect("worker failed after all joins");}
    println!("线程 {count} 总和 {total}");
}
