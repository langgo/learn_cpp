use std::path::Path;
fn main(){
    let base=Path::new("course");
    let csv = base.join("weather.csv");
    let tsv = base.join("weather.tsv");
    let same = csv.with_extension("summary") == tsv.with_extension("summary");
    println!("replacement collides={same}");
    for source in [csv, tsv, base.join(".weather")] {
        let summary = source.with_added_extension("summary");
        println!("name={:?} same_dir={}", summary.file_name().unwrap(), summary.parent() == source.parent());
    }
}
