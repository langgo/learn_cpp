use std::{rc::Rc,thread};
struct Report {
    rows: Vec<u16>,
    title: Rc<String>,
}

fn main(){
    let report = Report {
        rows: vec![3, 9],
        title: Rc::new(String::from("daily")),
    };
    let worker = thread::spawn(move || report.rows.into_iter().sum::<u16>());
    println!("title={} sum={}", report.title, worker.join().unwrap());
}
