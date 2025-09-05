
X=imread('sample_image2.png');
X=X(:,:,1);
%X= imresize(X,0.5);
fid = fopen('SOC_image2.dat', 'w');
X=cast(X,'uint8');
%fprintf(fid,'%d\n',size(X,1));
%fprintf(fid,'%d\n',size(X,2));
for i=1:size(X,1)
    for j=1:size(X,2)
       fprintf(fid,'%d\n',X(i,j)); 
    end
end
fclose(fid);
imshow(X)