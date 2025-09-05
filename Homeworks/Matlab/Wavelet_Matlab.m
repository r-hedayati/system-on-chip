                  %  wavelet  %
close all
clear all
img=im2double(imread('sample_image2.png'));
%img=img(:,:,1);
                 % DWT Lvl 1 %
                 
[A1,H1,V1,D1]=dwt2(img,'haar');

            % Ploting First Level %
figure(1);
subplot(2,2,1);
imshow(A1);
title('LL Sub-Band of Image');

figure(1);
subplot(2,2,2);
imshow(H1);
title('LH Sub-Band of Image');

figure(1);
subplot(2,2,3);
imshow(V1);
title('HL Sub-Band of Image');

figure(1);
subplot(2,2,4);
imshow(D1);
title('HH Sub-Band of Image');
suptitle('Wavelet Discrete Transform Level 1');

                    % DWT Lvl 2 %
                    
[A2,H2,V2,D2]=dwt2(A1,'haar');

              % Ploting Second Level %
figure(2);
subplot(2,2,1);
imshow(A2);
title('LL Sub-Band of Image');

figure(2);
subplot(2,2,2);
imshow(H2);
title('LH Sub-Band of Image');

figure(2);
subplot(2,2,3);
imshow(V2);
title('HL Sub-Band of Image');

figure(2);
subplot(2,2,4);
imshow(D2);
title('HH Sub-Band of Image');
suptitle('Wavelet Discrete Transform Level 2');

            % Inveresed Picture %

I1=idwt2(A1,H1,V1,D1,'haar');
I2=idwt2(A2,H2,V2,D2,'haar');

figure(3);
subplot(2,2,1);
imshow(img);
title('Main Picture');

figure(3);
subplot(2,2,2);
imshow(I1);
title('Lvl 1 idwt');

figure(3);
subplot(2,2,3);
imshow(I2);
title('lvl 2 idwt');
suptitle('Inversed Wavelet Discrete Transform');

%wavemenu
