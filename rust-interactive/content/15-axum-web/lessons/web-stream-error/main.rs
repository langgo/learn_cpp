use axum::{Router,body::{Body,Bytes},http::{Request,header},response::{IntoResponse,Response},routing::get};
use futures_util::{StreamExt,stream};
use tower::ServiceExt;
use http_body_util::BodyExt;
async fn download() -> Response {
    let source = stream::iter([
        Ok(Bytes::from_static(b"header")),
        Err(std::io::Error::other("archive read failed")),
    ]).inspect(|_| println!("body polled"));
    ([(header::CONTENT_TYPE, "application/octet-stream")], Body::from_stream(source)).into_response()
}

#[tokio::main(flavor="current_thread")]
async fn main(){let app=Router::new().route("/download",get(download));let r=app.oneshot(Request::get("/download").body(Body::empty()).unwrap()).await.unwrap();let media=r.headers()[header::CONTENT_TYPE].to_str().unwrap();println!("download status={} type={media}",r.status().as_u16());let mut body=r.into_body();let data=body.frame().await.unwrap().unwrap().into_data().unwrap();println!("frame={}",std::str::from_utf8(&data).unwrap());let error=body.frame().await.unwrap().unwrap_err();println!("frame_error={error}");}
